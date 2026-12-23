#pragma once
#include <juce_dsp/juce_dsp.h>

struct FxSettings
{
    bool  time = false, hole = false, zombie = false, stellar = false,
          flanger = false, psycho = false, reality = false;
    float dimension = 0.5f;   // overall wet amount
    float glitch    = 0.0f;
    float bpm       = 128.0f;
    bool  lsd       = false;
    float lsdShiftHz = 0.0f;  // extra drift for the Reality Shifter

    // Song position: when the host plays (and HOST SYNC is on), the stutter
    // grid and the Psycho-Panner follow it instead of running freely.
    bool   hostPlaying = false;
    double hostPpq     = 0.0;  // in beats, at the start of the block
};
#define OMNI_FX_HAS_HOST_POSITION 1

/** A fractional delay line with linear interpolation. */
class DelayLine
{
public:
    void prepare (int maxSamples)
    {
        buf.assign ((size_t) juce::nextPowerOfTwo (maxSamples + 4), 0.0f);
        mask = (int) buf.size() - 1;
        w = 0;
    }
    void reset() { std::fill (buf.begin(), buf.end(), 0.0f); w = 0; }
    void push (float x) noexcept { buf[(size_t) w] = x; w = (w + 1) & mask; }

    /** Read `delay` samples behind the most recently pushed sample. */
    float read (float delay) const noexcept
    {
        const float pos = (float) (w - 1) - delay;
        const int   i0  = (int) std::floor (pos);
        const float fr  = pos - (float) i0;
        const float a = buf[(size_t) (i0 & mask)];
        const float b = buf[(size_t) ((i0 + 1) & mask)];
        return a + (b - a) * fr;
    }
private:
    std::vector<float> buf;
    int mask = 0, w = 0;
};

/** 90-degree phase splitter (two allpass chains, Olli Niemitalo's
    coefficients). Feeds the Reality Shifter. */
class Hilbert
{
public:
    void reset() { for (auto& s : st) s = {}; delayQ = 0.0f; }
    void process (float x, float& i, float& q) noexcept;
private:
    struct AP { float x1 = 0, x2 = 0, y1 = 0, y2 = 0; };
    std::array<AP, 8> st;
    float delayQ = 0.0f;
};

class DimensionalFX
{
public:
    void prepare (double sampleRate, int maxBlock);
    void reset();
    void process (juce::AudioBuffer<float>& buffer, const FxSettings& s);

private:
    // The switchable effects, in signal order.
    enum Fx { fxReality, fxZombie, fxFlanger, fxStellar, fxPsycho, fxTime, fxHole, numFx };

    /** Each effect fades in and out over fadeSeconds; once faded out its
        memory is wiped so an old tail cannot return when it is switched on. */
    struct Fade { float gain = 0.0f; bool dirty = false; };
    static constexpr double fadeSeconds = 0.015;
    static constexpr int ttClearStep = 1 << 16;   // samples wiped per chunk

    static bool wanted (int fx, const FxSettings& s) noexcept;
    void processChunk (float* L, float* R, int n, const FxSettings& s, float dim);
    void runEffect (int fx, float* L, float* R, int n, const FxSettings& s, float dim);
    void clearEffect (int fx);
    void advanceTimeTravelClear();

    std::array<Fade, numFx> fades {};
    std::vector<float> dryL, dryR;
    int scratchSize = 0;
    float fadeStep = 0.001f;
    int ttClearPos = -1;   // >= 0 while the Time Travel buffers are being wiped

    void processGlitch       (float* L, float* R, int n, const FxSettings& s);
    void processReality      (float* L, float* R, int n, const FxSettings& s);
    void processZombie       (float* L, float* R, int n, float mix);
    void processFlanger      (float* L, float* R, int n, float mix);
    void processPsycho       (float* L, float* R, int n, float depth, float bpm, bool synced);
    void processTimeTravel   (float* L, float* R, int n, float mix, float bpm);

    double sr = 48000.0;
    juce::Random rng { 9000 };

    // Glitch
    std::vector<float> histL, histR;
    int histW = 0, histMask = 0;
    double sixteenthPos = 0.0;
    bool  stutterOn = false;
    int   stutterStart = 0, stutterLen = 1, stutterPos = 0;
    float holdL = 0, holdR = 0;
    int   holdCount = 0;

    // Reality Shifter
    Hilbert hilL, hilR;
    double shiftPhase = 0.0;

    // Zombie Chorus
    DelayLine chorusL, chorusR;
    double chorusPhase[3] {};

    // Quantum Flanger
    DelayLine flangeL, flangeR;
    double flangePhase = 0.0;
    float  flangeFbL = 0, flangeFbR = 0;
    int    quantumJumpCounter = 0;

    // Interstellar Phaser
    juce::dsp::Phaser<float> phaser;

    // Psycho-Panner
    double panPhase = 0.0, beatPos = 0.0;
    float  panRate = 1.0f;

    // Time Travel Delay (reverse)
    std::vector<float> ttL, ttR;
    int ttW = 0, ttMask = 0;
    double ttPhase = 0.0;
    float ttFbL = 0, ttFbR = 0;

    // Black Hole Reverb
    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters lastReverb;
};
