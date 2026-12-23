#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>

/*  Every parameter of the OMNISYNTH 9000 X.
    The marketing names are on the left, what they actually do is in the
    comment on the right. We believe in transparency, if not in time.        */

namespace ids
{
    // Oscillator / generator
    inline constexpr const char* generator   = "generator";   // oscillator model (4 models)
    inline constexpr const char* morph       = "morph";       // AI MORPH: wave-shape morph
    inline constexpr const char* morphAuto   = "morphAuto";   // AI MORPH ON: morph drifts by itself
    inline constexpr const char* quantum     = "quantum";     // QUANTUM RANDOMIZER: random detune/phase per note
    inline constexpr const char* infinity    = "infinity";    // INFINITY: ... and it keeps re-randomising

    // The big knob row
    inline constexpr const char* chaos       = "chaos";       // random-walk drift of pitch and filter
    inline constexpr const char* glitch      = "glitch";      // bit-crush, sample-rate decimation, stutter
    inline constexpr const char* spread      = "spread";      // unison detune and stereo width
    inline constexpr const char* mojo        = "mojo";        // saturation
    inline constexpr const char* bpm         = "bpm";         // tempo for LFOs, stutter and delay
    inline constexpr const char* antiReality = "antiReality"; // ring-mod + wavefolder
    inline constexpr const char* density     = "density";     // unison voices per note (1..7)
    inline constexpr const char* brainwave   = "brainwave";   // LFO depth onto the filter
    inline constexpr const char* frequency   = "frequency";   // filter cutoff
    inline constexpr const char* selfLoop    = "selfLoop";    // filter resonance (rings strongly, never self-oscillates)

    // Envelope
    inline constexpr const char* attack      = "attack";
    inline constexpr const char* decay       = "decay";
    inline constexpr const char* sustain     = "sustain";
    inline constexpr const char* release     = "release";
    inline constexpr const char* filterEnv   = "filterEnv";   // envelope -> cutoff, bipolar
    inline constexpr const char* glide       = "glide";       // WARP: portamento

    // Dimensional FX
    inline constexpr const char* fxTime      = "fxTime";      // Time Travel Delay (reverse delay)
    inline constexpr const char* fxHole      = "fxHole";      // Black Hole Reverb
    inline constexpr const char* fxZombie    = "fxZombie";    // Zombie Chorus
    inline constexpr const char* fxStellar   = "fxStellar";   // Interstellar Phaser
    inline constexpr const char* fxFlanger   = "fxFlanger";   // Quantum Flanger
    inline constexpr const char* fxPsycho    = "fxPsycho";    // Psycho-Panner
    inline constexpr const char* fxReality   = "fxReality";   // Reality Shifter (frequency shifter)
    inline constexpr const char* dimension   = "dimension";   // global FX wet amount

    inline constexpr const char* lsd         = "lsd";         // LSD MODE: Low-frequency Stochastic Drift
    inline constexpr const char* volume      = "volume";
    inline constexpr const char* sync        = "sync";        // follow host tempo and beat position
}

/** The mod matrix: 4 sources x 6 targets, each cell on or off. */
namespace matrix
{
    inline constexpr int numSources = 4;
    inline constexpr int numTargets = 6;

    inline const std::array<const char*, numSources> sourceNames { "LFO A", "LFO B", "CHAOS", "VELO" };
    inline const std::array<const char*, numTargets> targetNames { "PITCH", "CUTOFF", "MORPH", "ANTI", "PAN", "MOJO" };

    enum Target { pitch, cutoff, morph, anti, pan, mojo };

    inline juce::String paramId (int source, int target)
    {
        return "mx" + juce::String (source) + juce::String (target);
    }
}

namespace generators
{
    inline const juce::StringArray names { "Analog Morph", "Infinite Chaos", "Quantum Foam", "Gravity Well" };
}

namespace fxlist
{
    struct Entry { const char* id; const char* label; };
    inline const std::array<Entry, 7> entries {{
        { ids::fxTime,    "Time Travel Delay"  },
        { ids::fxHole,    "Black Hole Reverb"  },
        { ids::fxZombie,  "Zombie Chorus"      },
        { ids::fxStellar, "Interstellar Phaser"},
        { ids::fxFlanger, "Quantum Flanger"    },
        { ids::fxPsycho,  "Psycho-Panner"      },
        { ids::fxReality, "Reality Shifter"    },
    }};
}
