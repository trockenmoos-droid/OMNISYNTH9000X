#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include "Params.h"

/** A block-rate snapshot of everything a voice needs. The processor fills it
    once per audio block, the voices only ever read it. */
struct SharedState
{
    int   generator   = 0;
    float morph       = 0.3f;
    bool  morphAuto   = false;
    float quantum     = 0.2f;
    bool  infinity    = false;

    float chaos       = 0.0f;
    float spread      = 0.3f;
    float mojo        = 0.2f;
    float antiReality = 0.0f;
    int   density     = 3;
    float brainwave   = 0.0f;
    float frequency   = 8000.0f;
    float selfLoop    = 0.2f;

    float attack = 0.01f, decay = 0.4f, sustain = 0.7f, release = 0.6f;
    float filterEnv = 0.0f;   // -1..1, times four octaves
    float glide     = 0.0f;   // 0..1

    bool  lsd         = false;
    float lsdCutoffOct = 0.0f;   // global slow drift, only used in LSD mode
    float modWheel    = 0.0f;

    bool mx[matrix::numSources][matrix::numTargets] {};

    // Tempo-linked LFOs, in cycles. Value at sample i of the block is
    // phase + i * inc.
    double lfoPhaseA = 0.0, lfoIncA = 0.0;
    double lfoPhaseB = 0.0, lfoIncB = 0.0;
};

class OmniSound : public juce::SynthesiserSound
{
public:
    bool appliesToNote (int) override    { return true; }
    bool appliesToChannel (int) override { return true; }
};

/** Topology-preserving state-variable low-pass. Small, stable at high Q,
    and it does not mind having its cutoff moved every 16 samples. */
struct TptLowpass
{
    float g = 0.1f, k = 1.4f, a1 = 0.0f, a2 = 0.0f, a3 = 0.0f;
    float ic1 = 0.0f, ic2 = 0.0f;

    void set (float cutoffHz, float q, float sampleRate) noexcept
    {
        const float fc = juce::jlimit (20.0f, sampleRate * 0.45f, cutoffHz);
        g  = std::tan (juce::MathConstants<float>::pi * fc / sampleRate);
        k  = 1.0f / q;
        a1 = 1.0f / (1.0f + g * (g + k));
        a2 = g * a1;
        a3 = g * a2;
    }

    float process (float x) noexcept
    {
        const float v3 = x - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        return v2;
    }

    void reset() noexcept { ic1 = ic2 = 0.0f; }
};

class OmniVoice : public juce::SynthesiserVoice
{
public:
    /** lastNoteHz is shared by all voices, so glide starts from the previous note. */
    OmniVoice (const SharedState& s, double& lastNoteHz);

    bool canPlaySound (juce::SynthesiserSound* s) override { return dynamic_cast<OmniSound*> (s) != nullptr; }
    void startNote (int midiNote, float velocity, juce::SynthesiserSound*, int pitchWheel) override;
    void stopNote (float velocity, bool allowTailOff) override;
    void pitchWheelMoved (int value) override;
    void controllerMoved (int, int) override {}
    void renderNextBlock (juce::AudioBuffer<float>&, int startSample, int numSamples) override;
    void setCurrentPlaybackSampleRate (double newRate) override;

private:
    static constexpr int maxUnison = 7;
    static constexpr int controlRate = 16;

    struct Osc
    {
        double phase = 0.0, sub1 = 0.0, sub2 = 0.0, fmPhase = 0.0, ringPhase = 0.0;
        float  fmPrev = 0.0f;
        float  quantumCents = 0.0f;
        float  y1 = 0.0f, y2 = 0.0f;   // Quantum Foam resonator state
    };

    float renderOsc (int unisonIndex, double inc, float morph, float anti) noexcept;
    void  updateControl (int sampleIndexInBlock) noexcept;

    const SharedState& shared;
    double& lastNoteHz;
    float glideSemis = 0.0f;
    float lastEnv = 0.0f;

    // Declick for hard stops (voice stealing): the last output value of the
    // stopped note is faded to zero over a few milliseconds instead of jumping.
    static constexpr double residualSeconds = 0.008;
    float lastOutL = 0.0f, lastOutR = 0.0f, prevOutL = 0.0f, prevOutR = 0.0f;
    float residualL = 0.0f, residualR = 0.0f, slopeL = 0.0f, slopeR = 0.0f;
    int   residualLeft = 0, residualLength = 1;
    void  renderResidual (float* L, float* R, int startSample, int numSamples) noexcept;
    std::array<Osc, maxUnison> oscs;
    juce::ADSR env;
    TptLowpass filterL, filterR;
    juce::Random rng;

    double sampleRate = 48000.0;
    double baseHz = 440.0;
    float  velocity = 1.0f;
    float  bendSemis = 0.0f;
    bool   keyHeld = false;

    // Per-voice personality
    float chaosValue = 0.0f, chaosTarget = 0.0f;
    int   chaosCounter = 0;
    double morphDriftPhase = 0.0, lsdPhase = 0.0;
    float  lsdRate = 0.2f;

    // Control-rate results
    float ctlMorph = 0.0f, ctlAnti = 0.0f, ctlMojo = 0.0f, ctlPan = 0.0f;
    std::array<double, maxUnison> ctlInc {};
    std::array<float,  maxUnison> panL {}, panR {};
    float foamR = 0.99f;
    std::array<float, maxUnison> foamCos {};
    int unison = 1;
};
