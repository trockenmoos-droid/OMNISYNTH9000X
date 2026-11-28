#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

namespace presets
{
    struct Preset
    {
        const char* name;
        bool otherDimension;    // false: has its own button; true: lives in the drop-down
        std::vector<std::pair<juce::String, float>> values;
    };

    const std::vector<Preset>& all();

    /** Resets every parameter to its default, then applies the preset. */
    void apply (juce::AudioProcessorValueTreeState&, int index);

    /** CAT AI: a cat walks across the panel. Returns what the cat was thinking. */
    juce::String catAI (juce::AudioProcessorValueTreeState&, juce::Random&);
}
