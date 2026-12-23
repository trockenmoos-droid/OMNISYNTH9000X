#include "Voice.h"

namespace
{
    constexpr float twoPi = juce::MathConstants<float>::twoPi;
    constexpr float pi    = juce::MathConstants<float>::pi;

    inline float polyBlep (double t, double dt) noexcept
    {
        if (t < dt)        { t /= dt;               return (float) (t + t - t * t - 1.0); }
        if (t > 1.0 - dt)  { t = (t - 1.0) / dt;    return (float) (t * t + t + t + 1.0); }
        return 0.0f;
    }

    inline float blepSaw (double ph, double inc) noexcept
    {
        return (float) (2.0 * ph - 1.0) - polyBlep (ph, inc);
    }

    inline float blepSquare (double ph, double inc) noexcept
    {
        float v = ph < 0.5 ? 1.0f : -1.0f;
        v += polyBlep (ph, inc);
        double t2 = ph + 0.5; if (t2 >= 1.0) t2 -= 1.0;
        v -= polyBlep (t2, inc);
        return v;
    }

    inline void wrap (double& p) noexcept { if (p >= 1.0) p -= std::floor (p); }
}

OmniVoice::OmniVoice (const SharedState& s, double& lastHz) : shared (s), lastNoteHz (lastHz)
{
    rng.setSeedRandomly();
}

void OmniVoice::setCurrentPlaybackSampleRate (double newRate)
{
    juce::SynthesiserVoice::setCurrentPlaybackSampleRate (newRate);
    if (newRate > 0.0)
    {
        sampleRate = newRate;
        env.setSampleRate (newRate);
    }
}

void OmniVoice::startNote (int midiNote, float vel, juce::SynthesiserSound*, int pitchWheel)
{
    baseHz   = juce::MidiMessage::getMidiNoteInHertz (midiNote);

    // WARP: start from wherever the previous note was and slide home.
    glideSemis = (shared.glide > 0.001f && lastNoteHz > 0.0)
                   ? (float) (12.0 * std::log2 (lastNoteHz / baseHz)) : 0.0f;
    lastNoteHz = baseHz;
    lastEnv = 0.0f;
    velocity = vel;
    pitchWheelMoved (pitchWheel);

    // The Quantum Randomizer: every note collapses into its own little
    // universe of detune and phase.
    for (auto& o : oscs)
    {
        o.phase        = shared.density > 1 ? rng.nextDouble() : rng.nextDouble() * shared.quantum;
        o.sub1 = o.sub2 = 0.0;
        o.fmPhase      = rng.nextDouble();
        o.ringPhase    = rng.nextDouble();
        o.fmPrev       = 0.0f;
        o.quantumCents = (rng.nextFloat() * 2.0f - 1.0f) * shared.quantum * 25.0f;
        o.y1 = o.y2    = 0.0f;
    }

    chaosValue      = (rng.nextFloat() * 2.0f - 1.0f) * 0.3f;
    chaosTarget     = chaosValue;
    chaosCounter    = 0;
    morphDriftPhase = rng.nextDouble();
    lsdPhase        = rng.nextDouble();
    lsdRate         = 0.13f + rng.nextFloat() * 0.25f;

    filterL.reset();
    filterR.reset();

    env.setParameters ({ shared.attack, shared.decay, shared.sustain, shared.release });
    env.noteOn();
    keyHeld = true;
}

void OmniVoice::stopNote (float, bool allowTailOff)
{
    keyHeld = false;

    if (allowTailOff)
    {
        env.noteOff();
    }
    else
    {
        // Hard stop, usually because the synth steals this voice for a new
        // note. Hand the last output value to the declick ramp so the
        // waveform does not jump to zero.
        residualL = lastOutL;
        residualR = lastOutR;
        slopeL = lastOutL - prevOutL;     // keep moving the way the wave was moving
        slopeR = lastOutR - prevOutR;
        residualLength = juce::jmax (1, (int) (residualSeconds * sampleRate));
        residualLeft = residualLength;
        lastOutL = lastOutR = prevOutL = prevOutR = 0.0f;
        env.reset();
        clearCurrentNote();
    }
}

void OmniVoice::renderResidual (float* L, float* R, int startSample, int numSamples) noexcept
{
    const int n = juce::jmin (numSamples, residualLeft);
    for (int i = 0; i < n; ++i)
    {
        // Raised-cosine fade: starts and ends without a kink.
        const float x = 1.0f - (float) (residualLeft - i) / (float) residualLength;
        const float g = 0.5f + 0.5f * std::cos (juce::MathConstants<float>::pi * x);
        const float k = (float) (residualLength - residualLeft + i + 1);
        L[startSample + i] += (residualL + slopeL * k) * g;
        if (R != nullptr) R[startSample + i] += (residualR + slopeR * k) * g;
    }
    residualLeft -= n;
}

void OmniVoice::pitchWheelMoved (int value)
{
    bendSemis = (float) (value - 8192) / 8192.0f * 2.0f;
}

void OmniVoice::updateControl (int i) noexcept
{
    const auto& s = shared;
    const float ctlSeconds = (float) controlRate / (float) sampleRate;

    // CHAOS: a random walk whose speed and reach grow with the knob.
    const int interval = juce::jmax (controlRate, (int) (sampleRate / (0.4 + s.chaos * 22.0)));
    chaosCounter += controlRate;
    if (chaosCounter >= interval)
    {
        chaosCounter = 0;
        chaosTarget = rng.nextFloat() * 2.0f - 1.0f;
    }
    const float chaosGlide = 1.0f - std::exp (-(float) controlRate / ((float) interval * 0.4f));
    chaosValue += (chaosTarget - chaosValue) * chaosGlide;

    // Modulation sources
    const double pa = s.lfoPhaseA + (double) i * s.lfoIncA;
    const double pb = s.lfoPhaseB + (double) i * s.lfoIncB;
    const float lfoA = std::sin (twoPi * (float) (pa - std::floor (pa)));
    const float fb   = (float) (pb - std::floor (pb));
    const float lfoB = fb < 0.5f ? (4.0f * fb - 1.0f) : (3.0f - 4.0f * fb);
    const float src[matrix::numSources] { lfoA, lfoB, chaosValue, velocity };

    float mod[matrix::numTargets] {};
    for (int si = 0; si < matrix::numSources; ++si)
        for (int t = 0; t < matrix::numTargets; ++t)
            if (s.mx[si][t])
                mod[t] += src[si];

    // LSD mode: Low-frequency Stochastic Drift. Every voice wobbles in its
    // own private tempo.
    float lsdWobble = 0.0f;
    if (s.lsd)
    {
        lsdPhase += (double) (lsdRate * ctlSeconds);
        wrap (lsdPhase);
        lsdWobble = 0.22f * std::sin (twoPi * (float) lsdPhase);
    }

    if (s.morphAuto)
    {
        morphDriftPhase += 0.11 * ctlSeconds;
        wrap (morphDriftPhase);
    }
    const float morphDrift = s.morphAuto ? 0.35f * std::sin (twoPi * (float) morphDriftPhase) : 0.0f;

    ctlMorph = juce::jlimit (0.0f, 1.0f, s.morph + morphDrift + mod[matrix::morph] * 0.35f);
    ctlAnti  = juce::jlimit (0.0f, 1.0f, s.antiReality + mod[matrix::anti] * 0.35f);
    ctlMojo  = juce::jlimit (0.0f, 1.0f, s.mojo + mod[matrix::mojo] * 0.35f);
    ctlPan   = juce::jlimit (-1.0f, 1.0f, mod[matrix::pan] * 0.7f);

    if (std::abs (glideSemis) > 0.0f)
    {
        const float tau = 0.015f + s.glide * s.glide * 0.8f;
        glideSemis *= std::exp (-ctlSeconds / tau);
        if (std::abs (glideSemis) < 0.001f) glideSemis = 0.0f;   // close enough: arrived
    }

    const float pitchSemis = bendSemis + glideSemis
                           + chaosValue * s.chaos * 0.8f
                           + mod[matrix::pitch] * 0.5f
                           + lfoA * s.modWheel * 0.4f
                           + lsdWobble;

    // INFINITY: the randomiser never stops collapsing.
    if (s.infinity)
        for (auto& o : oscs)
            o.quantumCents = juce::jlimit (-45.0f, 45.0f,
                o.quantumCents + (rng.nextFloat() * 2.0f - 1.0f) * (0.3f + s.quantum * 1.5f));

    unison = juce::jlimit (1, maxUnison, s.density);
    const double base = baseHz * std::exp2 ((double) pitchSemis / 12.0) / sampleRate;

    for (int u = 0; u < unison; ++u)
    {
        const float pos = unison == 1 ? 0.0f : ((float) u / (float) (unison - 1)) * 2.0f - 1.0f;
        const float cents = pos * s.spread * 30.0f + oscs[(size_t) u].quantumCents;
        ctlInc[(size_t) u] = juce::jmin (0.45, base * std::exp2 ((double) cents / 1200.0));

        const float p = juce::jlimit (-1.0f, 1.0f, pos * s.spread + ctlPan);
        const float angle = (p + 1.0f) * pi * 0.25f;
        panL[(size_t) u] = std::cos (angle);
        panR[(size_t) u] = std::sin (angle);

        if (s.generator == 2)
            foamCos[(size_t) u] = std::cos (twoPi * (float) ctlInc[(size_t) u]);
    }
    foamR = 0.9995f - ctlMorph * 0.012f;

    // Filter: cutoff moved by envelope, BRAINWAVE (LFO A), chaos, matrix
    const float cutOct = lastEnv * s.filterEnv * 4.0f
                       + lfoA * s.brainwave * 3.0f
                       + chaosValue * s.chaos * 1.8f
                       + mod[matrix::cutoff] * 2.0f
                       + (s.lsd ? s.lsdCutoffOct : 0.0f);
    const float cutoff = s.frequency * std::exp2 (cutOct);
    const float q = 0.55f + s.selfLoop * s.selfLoop * 16.0f;
    filterL.set (cutoff, q, (float) sampleRate);
    filterR.set (cutoff, q, (float) sampleRate);
}

float OmniVoice::renderOsc (int u, double inc, float m, float anti) noexcept
{
    auto& o = oscs[(size_t) u];
    float x = 0.0f;

    switch (shared.generator)
    {
        default:
        case 0: // Analog Morph: sine -> triangle -> saw -> square
        {
            const float sine = std::sin (twoPi * (float) o.phase);
            const float tri  = 1.0f - 4.0f * std::abs ((float) o.phase - 0.5f);
            if (m < 1.0f / 3.0f)
            {
                const float t = m * 3.0f;
                x = sine + (tri - sine) * t;
            }
            else if (m < 2.0f / 3.0f)
            {
                const float t = (m - 1.0f / 3.0f) * 3.0f;
                x = tri + (blepSaw (o.phase, inc) - tri) * t;
            }
            else
            {
                const float t = (m - 2.0f / 3.0f) * 3.0f;
                const float saw = blepSaw (o.phase, inc);
                x = saw + (blepSquare (o.phase, inc) * 0.8f - saw) * t;
            }
            break;
        }

        case 1: // Infinite Chaos: feedback FM, morph = index
        {
            o.fmPhase += inc * 1.4142135;
            wrap (o.fmPhase);
            const float fb = 0.2f + shared.chaos * 1.3f;
            const float modv = std::sin (twoPi * (float) o.fmPhase + fb * o.fmPrev);
            o.fmPrev = modv;
            x = std::sin (twoPi * (float) o.phase + m * 6.0f * modv);
            break;
        }

        case 2: // Quantum Foam: resonating noise grains around the pitch
        {
            const float noise = rng.nextFloat() * 2.0f - 1.0f;
            const float y = (1.0f - foamR) * 6.0f * noise + 2.0f * foamR * foamCos[(size_t) u] * o.y1 - foamR * foamR * o.y2;
            o.y2 = o.y1;
            o.y1 = y;
            const float sine = std::sin (twoPi * (float) o.phase);
            x = juce::jlimit (-1.5f, 1.5f, y) * (0.4f + m) + sine * (1.0f - m) * 0.6f;
            break;
        }

        case 3: // Gravity Well: saw plus two sub-octaves
        {
            o.sub1 += inc * 0.5; wrap (o.sub1);
            o.sub2 += inc * 0.25; wrap (o.sub2);
            const float saw = blepSaw (o.phase, inc);
            const float sq1 = blepSquare (o.sub1, inc * 0.5);
            const float s2  = std::sin (twoPi * (float) o.sub2);
            x = saw * (1.0f - m * 0.5f) + sq1 * m * 0.6f + s2 * m * 0.8f;
            break;
        }
    }

    o.phase += inc;
    wrap (o.phase);

    // ANTI-REALITY: ring modulation into a sine wavefolder.
    if (anti > 0.001f)
    {
        o.ringPhase += inc * (1.0 + anti * 5.37);
        wrap (o.ringPhase);
        const float ring = x + (x * std::sin (twoPi * (float) o.ringPhase) - x) * anti * 0.7f;
        const float fold = std::sin (ring * (1.0f + anti * 4.0f) * pi * 0.5f);
        x = ring + (fold - ring) * anti;
    }

    return x;
}

void OmniVoice::renderNextBlock (juce::AudioBuffer<float>& out, int startSample, int numSamples)
{
    if (residualLeft > 0)
        renderResidual (out.getWritePointer (0), out.getNumChannels() > 1 ? out.getWritePointer (1) : nullptr,
                        startSample, numSamples);

    if (! isVoiceActive())
        return;

    // Only while the key is held: juce::ADSR recomputes its release rate from
    // the sustain level here, which would stretch a release started mid-attack
    // to a minute and a half.
    if (keyHeld)
        env.setParameters ({ shared.attack, shared.decay, shared.sustain, shared.release });

    auto* L = out.getWritePointer (0);
    auto* R = out.getNumChannels() > 1 ? out.getWritePointer (1) : nullptr;

    const float veloGain = 0.35f + 0.65f * velocity;

    int done = 0;
    while (done < numSamples)
    {
        const int chunk = juce::jmin (controlRate, numSamples - done);
        updateControl (startSample + done);

        const float uniNorm = 1.0f / std::sqrt ((float) unison);
        const float drive   = 1.0f + ctlMojo * 9.0f;
        const float driveMix = juce::jmin (1.0f, ctlMojo * 3.0f);
        const float driveNorm = 1.0f / std::sqrt (drive);

        for (int n = 0; n < chunk; ++n)
        {
            float sl = 0.0f, sr = 0.0f;
            for (int u = 0; u < unison; ++u)
            {
                const float v = renderOsc (u, ctlInc[(size_t) u], ctlMorph, ctlAnti);
                sl += v * panL[(size_t) u];
                sr += v * panR[(size_t) u];
            }
            sl *= uniNorm;
            sr *= uniNorm;

            // MOJO
            if (driveMix > 0.0f)
            {
                sl += (std::tanh (sl * drive) * driveNorm * 1.6f - sl) * driveMix;
                sr += (std::tanh (sr * drive) * driveNorm * 1.6f - sr) * driveMix;
            }

            sl = filterL.process (sl);
            sr = filterR.process (sr);

            lastEnv = env.getNextSample();
            const float a = lastEnv * veloGain * 0.22f;
            const int idx = startSample + done + n;
            prevOutL = lastOutL;
            prevOutR = lastOutR;
            lastOutL = std::tanh (sl) * a;
            lastOutR = std::tanh (sr) * a;
            L[idx] += lastOutL;
            if (R != nullptr) R[idx] += lastOutR;
        }

        done += chunk;

        if (! env.isActive())
        {
            lastOutL = lastOutR = prevOutL = prevOutR = 0.0f;
            clearCurrentNote();
            break;
        }
    }
}
