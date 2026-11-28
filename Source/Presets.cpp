#include "Presets.h"
#include "Params.h"

namespace presets
{
using V = std::vector<std::pair<juce::String, float>>;

const std::vector<Preset>& all()
{
    // No presets were harmed during development.
    static const std::vector<Preset> list {
        { "BIG BANG (Init)", false, {} },

        { "COSMIC", false, V {
            { ids::morph, 0.55f }, { ids::morphAuto, 1 }, { ids::quantum, 0.4f }, { ids::density, 5 },
            { ids::spread, 0.6f }, { ids::chaos, 0.15f }, { ids::brainwave, 0.25f }, { ids::frequency, 3500 },
            { ids::selfLoop, 0.3f }, { ids::attack, 1.2f }, { ids::decay, 1.5f }, { ids::sustain, 0.8f },
            { ids::release, 3.0f }, { ids::bpm, 90 }, { ids::fxHole, 1 }, { ids::fxZombie, 1 },
            { ids::fxStellar, 1 }, { ids::dimension, 0.6f }, { "mx11", 1 }, { "mx04", 1 } } },

        { "GRAVITY", false, V {
            { ids::generator, 3 }, { ids::morph, 0.7f }, { ids::density, 1 }, { ids::spread, 0.0f },
            { ids::frequency, 900 }, { ids::selfLoop, 0.35f }, { ids::mojo, 0.45f }, { ids::attack, 0.003f },
            { ids::decay, 0.35f }, { ids::sustain, 0.6f }, { ids::release, 0.2f }, { ids::quantum, 0.05f },
            { ids::dimension, 0.3f }, { "mx31", 1 } } },

        { "AI DREAMS", false, V {
            { ids::generator, 1 }, { ids::morph, 0.35f }, { ids::morphAuto, 1 }, { ids::quantum, 0.5f },
            { ids::infinity, 1 }, { ids::density, 4 }, { ids::spread, 0.5f }, { ids::chaos, 0.25f },
            { ids::frequency, 5000 }, { ids::attack, 0.4f }, { ids::decay, 1.0f }, { ids::sustain, 0.7f },
            { ids::release, 2.5f }, { ids::fxTime, 1 }, { ids::fxHole, 1 }, { ids::fxReality, 1 },
            { ids::dimension, 0.55f }, { "mx12", 1 }, { "mx22", 1 } } },

        { "BASSHOLE", false, V {
            { ids::generator, 3 }, { ids::morph, 0.9f }, { ids::density, 2 }, { ids::spread, 0.15f },
            { ids::mojo, 0.75f }, { ids::antiReality, 0.2f }, { ids::frequency, 400 }, { ids::selfLoop, 0.6f },
            { ids::brainwave, 0.45f }, { ids::bpm, 140 }, { ids::attack, 0.002f }, { ids::decay, 0.25f },
            { ids::sustain, 0.85f }, { ids::release, 0.15f }, { ids::fxFlanger, 1 }, { ids::dimension, 0.35f },
            { "mx35", 1 } } },

        { "NOISE", false, V {
            { ids::generator, 2 }, { ids::morph, 0.85f }, { ids::density, 3 }, { ids::spread, 0.7f },
            { ids::chaos, 0.6f }, { ids::glitch, 0.45f }, { ids::frequency, 9000 }, { ids::selfLoop, 0.25f },
            { ids::attack, 0.01f }, { ids::decay, 0.3f }, { ids::sustain, 0.5f }, { ids::release, 1.0f },
            { ids::fxPsycho, 1 }, { ids::fxTime, 1 }, { ids::dimension, 0.5f } } },

        { "QUANTUM", false, V {
            { ids::generator, 2 }, { ids::morph, 0.3f }, { ids::quantum, 0.9f }, { ids::infinity, 1 },
            { ids::density, 7 }, { ids::spread, 0.4f }, { ids::chaos, 0.35f }, { ids::frequency, 7000 },
            { ids::attack, 0.05f }, { ids::decay, 0.8f }, { ids::sustain, 0.6f }, { ids::release, 1.8f },
            { ids::fxFlanger, 1 }, { ids::fxHole, 1 }, { ids::dimension, 0.5f }, { "mx20", 1 } } },

        { "RAVE", false, V {
            { ids::morph, 0.72f }, { ids::density, 7 }, { ids::spread, 0.55f }, { ids::mojo, 0.35f },
            { ids::frequency, 2800 }, { ids::selfLoop, 0.45f }, { ids::brainwave, 0.3f }, { ids::bpm, 138 },
            { ids::attack, 0.002f }, { ids::decay, 0.3f }, { ids::sustain, 0.65f }, { ids::release, 0.35f },
            { ids::fxZombie, 1 }, { ids::fxTime, 1 }, { ids::dimension, 0.4f }, { "mx31", 1 } } },

        { "PRISM", false, V {
            { ids::morph, 0.5f }, { ids::morphAuto, 1 }, { ids::density, 3 }, { ids::spread, 0.25f },
            { ids::frequency, 2200 }, { ids::selfLoop, 0.5f }, { ids::brainwave, 0.2f }, { ids::bpm, 64 },
            { ids::attack, 0.8f }, { ids::decay, 2.0f }, { ids::sustain, 0.7f }, { ids::release, 3.0f },
            { ids::fxStellar, 1 }, { ids::fxHole, 1 }, { ids::fxTime, 1 }, { ids::dimension, 0.65f },
            { "mx04", 1 } } },

        // --- OTHER DIMENSION ---------------------------------------------------
        { "Toaster Mode", true, V {
            { ids::generator, 1 }, { ids::morph, 0.7f }, { ids::chaos, 0.4f }, { ids::glitch, 0.75f },
            { ids::density, 1 }, { ids::frequency, 6000 }, { ids::attack, 0.001f }, { ids::decay, 0.15f },
            { ids::sustain, 0.0f }, { ids::release, 0.1f }, { ids::bpm, 160 }, { ids::fxPsycho, 1 },
            { ids::dimension, 0.5f }, { "mx13", 1 } } },

        { "Neighbour Destroyer", true, V {
            { ids::generator, 3 }, { ids::morph, 1.0f }, { ids::density, 7 }, { ids::spread, 0.8f },
            { ids::mojo, 1.0f }, { ids::antiReality, 0.55f }, { ids::frequency, 1600 }, { ids::selfLoop, 0.7f },
            { ids::brainwave, 0.6f }, { ids::bpm, 174 }, { ids::glitch, 0.3f }, { ids::attack, 0.001f },
            { ids::decay, 0.4f }, { ids::sustain, 0.9f }, { ids::release, 0.3f }, { ids::fxFlanger, 1 },
            { ids::fxHole, 1 }, { ids::dimension, 0.4f }, { ids::volume, -9.0f } } },

        { "Jupiter Aligned", true, V {
            { ids::morph, 0.15f }, { ids::morphAuto, 1 }, { ids::density, 7 }, { ids::spread, 0.9f },
            { ids::quantum, 0.6f }, { ids::frequency, 4000 }, { ids::attack, 2.5f }, { ids::decay, 2.0f },
            { ids::sustain, 0.9f }, { ids::release, 6.0f }, { ids::fxHole, 1 }, { ids::fxZombie, 1 },
            { ids::fxReality, 1 }, { ids::dimension, 0.75f } } },

        { "Raccoon Meditation", true, V {
            { ids::generator, 2 }, { ids::morph, 0.15f }, { ids::density, 2 }, { ids::spread, 0.3f },
            { ids::chaos, 0.1f }, { ids::frequency, 1800 }, { ids::selfLoop, 0.4f }, { ids::attack, 1.5f },
            { ids::decay, 2.0f }, { ids::sustain, 0.6f }, { ids::release, 5.0f }, { ids::bpm, 60 },
            { ids::fxHole, 1 }, { ids::fxStellar, 1 }, { ids::dimension, 0.7f } } },

        { "Moo More Sound", true, V {
            { ids::generator, 1 }, { ids::morph, 0.55f }, { ids::density, 3 }, { ids::spread, 0.2f },
            { ids::mojo, 0.4f }, { ids::antiReality, 0.15f }, { ids::frequency, 1300 }, { ids::selfLoop, 0.55f },
            { ids::brainwave, 0.35f }, { ids::bpm, 75 }, { ids::attack, 0.08f }, { ids::decay, 0.6f },
            { ids::sustain, 0.6f }, { ids::release, 0.6f }, { ids::fxZombie, 1 }, { ids::dimension, 0.45f },
            { "mx00", 1 }, { "mx11", 1 } } },

        { "Built-in LSD Mode", true, V {
            { ids::morph, 0.4f }, { ids::lsd, 1 }, { ids::morphAuto, 1 }, { ids::density, 5 },
            { ids::spread, 0.5f }, { ids::frequency, 3000 }, { ids::selfLoop, 0.4f }, { ids::attack, 0.3f },
            { ids::decay, 1.0f }, { ids::sustain, 0.8f }, { ids::release, 2.5f }, { ids::fxReality, 1 },
            { ids::fxStellar, 1 }, { ids::fxTime, 1 }, { ids::fxHole, 1 }, { ids::dimension, 0.6f } } },

        { "Works With Coffee", true, V {
            { ids::morph, 0.62f }, { ids::density, 2 }, { ids::spread, 0.2f }, { ids::chaos, 0.5f },
            { ids::frequency, 3500 }, { ids::selfLoop, 0.3f }, { ids::bpm, 172 }, { ids::brainwave, 0.25f },
            { ids::attack, 0.001f }, { ids::decay, 0.18f }, { ids::sustain, 0.2f }, { ids::release, 0.2f },
            { ids::fxTime, 1 }, { ids::dimension, 0.35f }, { "mx20", 1 } } },
    };
    return list;
}

static void set (juce::AudioProcessorValueTreeState& s, const juce::String& id, float value)
{
    if (auto* p = s.getParameter (id))
        p->setValueNotifyingHost (p->convertTo0to1 (value));
}

void apply (juce::AudioProcessorValueTreeState& s, int index)
{
    const auto& list = all();
    if (! juce::isPositiveAndBelow (index, (int) list.size()))
        return;

    for (auto* p : s.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            if (rp->getParameterID() != ids::volume)
                rp->setValueNotifyingHost (rp->getDefaultValue());

    set (s, ids::volume, -6.0f);

    for (const auto& [id, v] : list[(size_t) index].values)
        set (s, id, v);
}

juce::String catAI (juce::AudioProcessorValueTreeState& s, juce::Random& r)
{
    auto chance = [&r] (float p) { return r.nextFloat() < p ? 1.0f : 0.0f; };

    set (s, ids::generator,   (float) r.nextInt (4));
    set (s, ids::morph,       r.nextFloat());
    set (s, ids::morphAuto,   chance (0.4f));
    set (s, ids::quantum,     r.nextFloat() * 0.8f);
    set (s, ids::infinity,    chance (0.25f));
    set (s, ids::chaos,       r.nextFloat() * 0.6f);
    set (s, ids::glitch,      chance (0.3f) * r.nextFloat() * 0.6f);
    set (s, ids::spread,      r.nextFloat() * 0.8f);
    set (s, ids::mojo,        r.nextFloat() * 0.7f);
    set (s, ids::bpm,         70.0f + r.nextFloat() * 105.0f);
    set (s, ids::antiReality, chance (0.4f) * r.nextFloat() * 0.6f);
    set (s, ids::density,     (float) (1 + r.nextInt (7)));
    set (s, ids::brainwave,   r.nextFloat() * 0.5f);
    set (s, ids::frequency,   400.0f * std::pow (30.0f, r.nextFloat()));
    set (s, ids::selfLoop,    r.nextFloat() * 0.7f);

    const bool pad = r.nextBool();
    set (s, ids::attack,  pad ? 0.3f + r.nextFloat() * 1.5f : 0.001f + r.nextFloat() * 0.02f);
    set (s, ids::decay,   0.1f + r.nextFloat() * 1.5f);
    set (s, ids::sustain, r.nextFloat());
    set (s, ids::release, pad ? 1.0f + r.nextFloat() * 3.0f : 0.05f + r.nextFloat() * 0.5f);

    for (const auto& fx : fxlist::entries)
        set (s, fx.id, chance (0.35f));
    set (s, ids::dimension, 0.3f + r.nextFloat() * 0.5f);
    set (s, ids::lsd, chance (0.15f));

    for (int si = 0; si < matrix::numSources; ++si)
        for (int t = 0; t < matrix::numTargets; ++t)
            set (s, matrix::paramId (si, t), chance (0.12f));

    static const char* thoughts[] {
        "walked across the MOJO knob",
        "knocked the filter off the table",
        "sat on LSD MODE because it was warm",
        "demanded food at an odd BPM",
        "chased the LFO into another dimension",
        "fell asleep on the mod matrix",
        "saw a laser pointer in the spectrum",
        "pushed the reverb into the black hole",
        "is now in charge of your career",
        "rejected 9 patches, kept this one",
        "says this one is the hit",
        "meowed at Jupiter",
    };
    return juce::String ("CAT AI ") + thoughts[r.nextInt ((int) std::size (thoughts))];
}
}
