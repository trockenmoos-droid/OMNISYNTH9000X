#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace presets
{
    /** The nine categories: one button each on the panel. */
    inline const juce::StringArray categories { "COSMIC", "GRAVITY", "AI DREAMS", "BASSHOLE", "NOISE",
                                                "QUANTUM", "RAVE", "PRISM", "OTHER DIMENSION" };

    inline constexpr const char* defaultAuthor = "trockenmoos";

    struct Preset
    {
        juce::String category;
        juce::String name;
        juce::String author;
        std::vector<std::pair<juce::String, float>> values;
    };

    /** All factory presets, grouped by category in panel order. */
    const std::vector<Preset>& all();

    /** Problems found while parsing the preset table (unknown keys, bad
        values). Empty when everything is fine; checked by the render test. */
    const juce::StringArray& parseErrors();

    /** Indices of all presets in one category. */
    std::vector<int> inCategory (const juce::String& category);

    /** The Volume the factory presets were levelled at. */
    inline constexpr float defaultVolumeDb = -6.0f;

    /** Resets every sound parameter to its default, then applies the preset.
        Volume and Host Sync are personal settings and are left alone.
        Returns the preset's level correction in dB (its loudness match),
        which the processor adds to the user's Volume. */
    float apply (juce::AudioProcessorValueTreeState&, int index);

    /** CAT AI: a cat walks across the panel. Returns what the cat was thinking. */
    juce::String catAI (juce::AudioProcessorValueTreeState&, juce::Random&);
}
