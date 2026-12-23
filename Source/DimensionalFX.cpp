#include "DimensionalFX.h"

namespace
{
    constexpr double twoPiD = juce::MathConstants<double>::twoPi;
    constexpr float  piF    = juce::MathConstants<float>::pi;

    constexpr float hilbertA[8] {
        // path I                                       // path Q
        0.6923878f, 0.9360654322959f, 0.9882295226860f, 0.9987488452737f,
        0.4021921162426f, 0.8561710882420f, 0.9722909545651f, 0.9952884791278f
    };
}

//==============================================================================
void Hilbert::process (float x, float& i, float& q) noexcept
{
    auto runChain = [this] (float in, int first) noexcept
    {
        float v = in;
        for (int k = first; k < first + 4; ++k)
        {
            auto& s = st[(size_t) k];
            const float a2 = hilbertA[k] * hilbertA[k];
            const float y = a2 * (v + s.y2) - s.x2;
            s.x2 = s.x1; s.x1 = v;
            s.y2 = s.y1; s.y1 = y;
            v = y;
        }
        return v;
    };

    i = runChain (x, 0);
    const float qNow = runChain (x, 4);
    q = delayQ;
    delayQ = qNow;
}

//==============================================================================
void DimensionalFX::prepare (double sampleRate, int maxBlock)
{
    sr = sampleRate;

    const int hist = juce::nextPowerOfTwo ((int) (sr * 2.0));
    histL.assign ((size_t) hist, 0.0f);
    histR.assign ((size_t) hist, 0.0f);
    histMask = hist - 1;

    chorusL.prepare ((int) (sr * 0.06));
    chorusR.prepare ((int) (sr * 0.06));
    flangeL.prepare ((int) (sr * 0.02));
    flangeR.prepare ((int) (sr * 0.02));

    const int tt = juce::nextPowerOfTwo ((int) (sr * 6.0));
    ttL.assign ((size_t) tt, 0.0f);
    ttR.assign ((size_t) tt, 0.0f);
    ttMask = tt - 1;

    juce::dsp::ProcessSpec spec { sr, (juce::uint32) juce::jmax (1, maxBlock), 2 };
    phaser.prepare (spec);
    phaser.setRate (0.17f);
    phaser.setDepth (0.85f);
    phaser.setCentreFrequency (900.0f);
    phaser.setFeedback (0.6f);

    reverb.prepare (spec);

    scratchSize = juce::jmax (512, maxBlock);
    dryL.assign ((size_t) scratchSize, 0.0f);
    dryR.assign ((size_t) scratchSize, 0.0f);
    fadeStep = (float) (1.0 / (fadeSeconds * sr));
    reset();
}

void DimensionalFX::reset()
{
    std::fill (histL.begin(), histL.end(), 0.0f);
    std::fill (histR.begin(), histR.end(), 0.0f);
    histW = 0; sixteenthPos = 0.0; stutterOn = false; holdCount = 0;
    hilL.reset(); hilR.reset(); shiftPhase = 0.0;
    chorusL.reset(); chorusR.reset();
    flangeL.reset(); flangeR.reset(); flangeFbL = flangeFbR = 0.0f;
    std::fill (ttL.begin(), ttL.end(), 0.0f);
    std::fill (ttR.begin(), ttR.end(), 0.0f);
    ttW = 0; ttPhase = 0.0; ttFbL = ttFbR = 0.0f;
    phaser.reset();
    reverb.reset();
    for (auto& f : fades) f = {};
    ttClearPos = -1;
    beatPos = panPhase = 0.0;
}

void DimensionalFX::process (juce::AudioBuffer<float>& buffer, const FxSettings& s)
{
    if (buffer.getNumChannels() < 2 || scratchSize == 0)
        return;

    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    const int n = buffer.getNumSamples();
    const float dim = juce::jlimit (0.0f, 1.0f, s.dimension + (s.lsd ? 0.2f : 0.0f));

    // Follow the song: stutter grid and Psycho-Panner phase from the host's
    // beat position. Every pan rate is a multiple of 1/4 cycle per beat, so
    // the phase is continuous across the bar lines where the rate changes.
    if (s.hostPlaying)
    {
        const double sixteenth = sr * 60.0 / juce::jmax (20.0f, s.bpm) / 4.0;
        const double q = s.hostPpq * 4.0;
        sixteenthPos = (q - std::floor (q)) * sixteenth;
        beatPos  = s.hostPpq;
        panPhase = beatPos * panRate - std::floor (beatPos * panRate);
    }

    for (int done = 0; done < n; done += scratchSize)
        processChunk (L + done, R + done, juce::jmin (scratchSize, n - done), s, dim);
}

bool DimensionalFX::wanted (int fx, const FxSettings& s) noexcept
{
    switch (fx)
    {
        case fxReality: return s.reality;
        case fxZombie:  return s.zombie;
        case fxFlanger: return s.flanger;
        case fxStellar: return s.stellar;
        case fxPsycho:  return s.psycho;
        case fxTime:    return s.time;
        case fxHole:    return s.hole;
        default:        return false;
    }
}

void DimensionalFX::processChunk (float* L, float* R, int n, const FxSettings& s, float dim)
{
    processGlitch (L, R, n, s);

    for (int fx = 0; fx < numFx; ++fx)
    {
        auto& f = fades[(size_t) fx];
        const bool want = wanted (fx, s);

        if (fx == fxTime && ttClearPos >= 0)
        {
            advanceTimeTravelClear();
            if (ttClearPos >= 0)
                continue;               // still wiping: stays silent, fades in afterwards
        }

        if (! want && f.gain <= 0.0f)
        {
            if (f.dirty) { clearEffect (fx); f.dirty = false; }
            continue;
        }

        const bool steady = want && f.gain >= 1.0f;
        if (! steady)
        {
            std::copy (L, L + n, dryL.begin());
            std::copy (R, R + n, dryR.begin());
        }

        runEffect (fx, L, R, n, s, dim);
        f.dirty = true;

        if (! steady)
        {
            float g = f.gain;
            const float step = want ? fadeStep : -fadeStep;
            for (int i = 0; i < n; ++i)
            {
                g = juce::jlimit (0.0f, 1.0f, g + step);
                L[i] = dryL[(size_t) i] + (L[i] - dryL[(size_t) i]) * g;
                R[i] = dryR[(size_t) i] + (R[i] - dryR[(size_t) i]) * g;
            }
            f.gain = g;

            if (! want && g <= 0.0f)
            {
                clearEffect (fx);
                f.dirty = false;
            }
        }
    }
}

void DimensionalFX::runEffect (int fx, float* L, float* R, int n, const FxSettings& s, float dim)
{
    float* chans[] { L, R };

    switch (fx)
    {
        case fxReality: processReality (L, R, n, s); break;
        case fxZombie:  processZombie  (L, R, n, 0.55f * dim); break;
        case fxFlanger: processFlanger (L, R, n, 0.5f * dim); break;
        case fxPsycho:  processPsycho  (L, R, n, 0.85f * dim, s.bpm, s.hostPlaying); break;
        case fxTime:    processTimeTravel (L, R, n, 0.4f * dim, s.bpm); break;

        case fxStellar:
        {
            phaser.setMix (0.6f * dim);
            juce::dsp::AudioBlock<float> block (chans, 2, (size_t) n);
            phaser.process (juce::dsp::ProcessContextReplacing<float> (block));
            break;
        }

        case fxHole:
        {
            juce::dsp::Reverb::Parameters p;
            p.roomSize   = 0.97f;
            p.damping    = 0.25f;
            p.width      = 1.0f;
            p.wetLevel   = 0.5f * dim;
            p.dryLevel   = 1.0f - 0.3f * dim;
            p.freezeMode = 0.0f;
            if (! juce::approximatelyEqual (p.wetLevel, lastReverb.wetLevel)
                || ! juce::approximatelyEqual (p.dryLevel, lastReverb.dryLevel))
            {
                reverb.setParameters (p);
                lastReverb = p;
            }
            juce::dsp::AudioBlock<float> block (chans, 2, (size_t) n);
            reverb.process (juce::dsp::ProcessContextReplacing<float> (block));
            break;
        }

        default: break;
    }
}

void DimensionalFX::clearEffect (int fx)
{
    // Small memories are wiped at once. The Time Travel buffers hold about
    // 4 MB, so they are wiped in steps over the next chunks instead.
    switch (fx)
    {
        case fxReality: hilL.reset(); hilR.reset(); break;
        case fxZombie:  chorusL.reset(); chorusR.reset(); break;
        case fxFlanger: flangeL.reset(); flangeR.reset(); flangeFbL = flangeFbR = 0.0f; break;
        case fxStellar: phaser.reset(); break;
        case fxHole:    reverb.reset(); break;
        case fxTime:    ttClearPos = 0; ttFbL = ttFbR = 0.0f; ttPhase = 0.0; break;
        default: break;
    }
}

void DimensionalFX::advanceTimeTravelClear()
{
    const size_t from = (size_t) ttClearPos;
    const size_t to = juce::jmin (ttL.size(), from + (size_t) ttClearStep);
    std::fill (ttL.begin() + (long) from, ttL.begin() + (long) to, 0.0f);
    std::fill (ttR.begin() + (long) from, ttR.begin() + (long) to, 0.0f);
    ttClearPos = to >= ttL.size() ? -1 : (int) to;
    if (ttClearPos < 0)
        ttW = 0;
}

//==============================================================================
void DimensionalFX::processGlitch (float* L, float* R, int n, const FxSettings& s)
{
    const float g = s.glitch;
    const double sixteenth = sr * 60.0 / juce::jmax (20.0f, s.bpm) / 4.0;
    const int   hold     = 1 + (int) (g * g * 24.0f);
    const float bits     = 16.0f - g * 11.0f;
    const float steps    = std::exp2 (bits - 1.0f);
    const float crushMix = juce::jmin (1.0f, g * 2.0f);
    const float stutterProb = (g - 0.35f) * 1.3f;

    for (int i = 0; i < n; ++i)
    {
        histL[(size_t) histW] = L[i];
        histR[(size_t) histW] = R[i];

        sixteenthPos += 1.0;
        if (sixteenthPos >= sixteenth)
        {
            sixteenthPos -= sixteenth;
            stutterOn = stutterProb > 0.0f && rng.nextFloat() < stutterProb;
            if (stutterOn)
            {
                static constexpr int divs[] { 2, 4, 8 };
                stutterLen   = juce::jmax (64, (int) (sixteenth / divs[rng.nextInt (3)]));
                stutterStart = (histW - stutterLen) & histMask;
                stutterPos   = 0;
            }
        }
        histW = (histW + 1) & histMask;

        if (g < 0.01f)
            continue;

        float xl = L[i], xr = R[i];

        if (stutterOn)
        {
            const int idx = (stutterStart + stutterPos) & histMask;
            const int edge = juce::jmin (stutterPos, stutterLen - 1 - stutterPos);
            const float fade = juce::jmin (1.0f, (float) edge / 32.0f);
            xl = histL[(size_t) idx] * fade;
            xr = histR[(size_t) idx] * fade;
            stutterPos = (stutterPos + 1) % stutterLen;
        }

        if (holdCount == 0)
        {
            holdL = std::round (xl * steps) / steps;
            holdR = std::round (xr * steps) / steps;
        }
        holdCount = (holdCount + 1) % hold;

        L[i] = xl + (holdL - xl) * crushMix;
        R[i] = xr + (holdR - xr) * crushMix;
    }
}

void DimensionalFX::processReality (float* L, float* R, int n, const FxSettings& s)
{
    const float shiftHz = 3.7f + s.lsdShiftHz;
    const double inc = (double) shiftHz / sr;
    const float mix = 0.5f * juce::jlimit (0.0f, 1.0f, s.dimension + (s.lsd ? 0.2f : 0.0f));

    for (int i = 0; i < n; ++i)
    {
        const float c  = (float) std::cos (twoPiD * shiftPhase);
        const float sn = (float) std::sin (twoPiD * shiftPhase);
        shiftPhase += inc;
        shiftPhase -= std::floor (shiftPhase);

        float iL, qL, iR, qR;
        hilL.process (L[i], iL, qL);
        hilR.process (R[i], iR, qR);

        // Up on the left, down on the right: reality, sheared.
        const float up   = iL * c - qL * sn;
        const float down = iR * c + qR * sn;
        L[i] += (up   - L[i]) * mix;
        R[i] += (down - R[i]) * mix;
    }
}

void DimensionalFX::processZombie (float* L, float* R, int n, float mix)
{
    static constexpr double rates[3] { 0.31, 0.47, 0.73 };
    const float base = (float) (sr * 0.016), depth = (float) (sr * 0.006);

    for (int i = 0; i < n; ++i)
    {
        chorusL.push (L[i]);
        chorusR.push (R[i]);

        float wl = 0.0f, wr = 0.0f;
        for (int t = 0; t < 3; ++t)
        {
            chorusPhase[t] += rates[t] / sr;
            if (chorusPhase[t] >= 1.0) chorusPhase[t] -= 1.0;
            const float a = (float) std::sin (twoPiD * chorusPhase[t]);
            const float b = (float) std::sin (twoPiD * (chorusPhase[t] + 0.33));
            wl += chorusL.read (base + depth * a);
            wr += chorusR.read (base + depth * b);
        }
        L[i] += (wl / 3.0f - L[i]) * mix;
        R[i] += (wr / 3.0f - R[i]) * mix;
    }
}

void DimensionalFX::processFlanger (float* L, float* R, int n, float mix)
{
    const float minD = (float) (sr * 0.0006), range = (float) (sr * 0.005);

    for (int i = 0; i < n; ++i)
    {
        // Quantum: once in a while the LFO tunnels to somewhere else.
        if (++quantumJumpCounter > (int) (sr * 1.7))
        {
            quantumJumpCounter = 0;
            if (rng.nextFloat() < 0.5f)
                flangePhase = rng.nextDouble();
        }

        flangePhase += 0.12 / sr;
        if (flangePhase >= 1.0) flangePhase -= 1.0;
        const float lfoL = 0.5f + 0.5f * (float) std::sin (twoPiD * flangePhase);
        const float lfoR = 0.5f + 0.5f * (float) std::sin (twoPiD * (flangePhase + 0.25));

        flangeL.push (L[i] + flangeFbL * 0.65f);
        flangeR.push (R[i] + flangeFbR * 0.65f);
        flangeFbL = flangeL.read (minD + range * lfoL);
        flangeFbR = flangeR.read (minD + range * lfoR);

        L[i] += (flangeFbL - L[i]) * mix;
        R[i] += (flangeFbR - R[i]) * mix;
    }
}

void DimensionalFX::processPsycho (float* L, float* R, int n, float depth, float bpm, bool synced)
{
    static constexpr float rates[] { 0.25f, 0.5f, 1.0f, 1.5f, 2.0f, 3.0f };
    const double beatInc = (double) bpm / 60.0 / sr;

    for (int i = 0; i < n; ++i)
    {
        const double before = beatPos;
        beatPos += beatInc;
        if ((juce::int64) (beatPos / 4.0) != (juce::int64) (before / 4.0))
            panRate = rates[rng.nextInt (6)];     // new bar, new personality

        panPhase += beatInc * panRate;
        panPhase -= std::floor (panPhase);

        const float p = (float) std::sin (twoPiD * panPhase);
        const float angle = (p + 1.0f) * piF * 0.25f;
        const float gl = std::cos (angle) * 1.41421356f;
        const float gr = std::sin (angle) * 1.41421356f;

        L[i] *= 1.0f + (gl - 1.0f) * depth;
        R[i] *= 1.0f + (gr - 1.0f) * depth;
    }
    if (! synced && beatPos > 4096.0) beatPos = std::fmod (beatPos, 4.0);
}

void DimensionalFX::processTimeTravel (float* L, float* R, int n, float mix, float bpm)
{
    // Reverse delay: dotted eighths played backwards, two overlapping readers
    // with Hann windows. Feedback crosses channels, so the past ping-pongs.
    const double D = sr * 60.0 / juce::jmax (20.0f, bpm) * 0.75;
    const double inc = 1.0 / D;

    auto readAt = [] (const std::vector<float>& b, int mask, double pos) noexcept
    {
        const int i0 = (int) std::floor (pos);
        const float fr = (float) (pos - i0);
        const float a = b[(size_t) (i0 & mask)];
        const float c = b[(size_t) ((i0 + 1) & mask)];
        return a + (c - a) * fr;
    };

    for (int i = 0; i < n; ++i)
    {
        ttL[(size_t) ttW] = L[i] + ttFbR * 0.45f;
        ttR[(size_t) ttW] = R[i] + ttFbL * 0.45f;

        float outL = 0.0f, outR = 0.0f;
        for (int r = 0; r < 2; ++r)
        {
            double p = ttPhase + 0.5 * r;
            if (p >= 1.0) p -= 1.0;
            const float w = std::sin (piF * (float) p);
            const double pos = (double) ttW - 1.0 - 2.0 * p * D;
            outL += readAt (ttL, ttMask, pos) * w * w;
            outR += readAt (ttR, ttMask, pos) * w * w;
        }

        ttPhase += inc;
        if (ttPhase >= 1.0) ttPhase -= 1.0;
        ttW = (ttW + 1) & ttMask;

        ttFbL = outL;
        ttFbR = outR;
        L[i] += outL * mix;
        R[i] += outR * mix;
    }
}
