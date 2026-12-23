#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

/** An on/off parameter that behaves exactly like juce::AudioParameterBool
    (same ID, name, default, 0/1 range, "On"/"Off" text, boolean to the host),
    except that setValue() stores 0 or 1 instead of the raw value it is given.

    juce::AudioParameterBool keeps whatever raw value a host sends (0.37 stays
    0.37), and its setValue() is private, so it cannot be fixed by subclassing.
    The state only stores 0 or 1, so after setStateInformation() getValue()
    differed from the value before saving, and pluginval reported the switch
    as "not restored". Rounding on the way in keeps both in agreement. */
class SwitchParameter : public juce::RangedAudioParameter
{
public:
    SwitchParameter (const juce::ParameterID& parameterId, const juce::String& parameterName, bool defaultValue)
        : juce::RangedAudioParameter (parameterId, parameterName),
          value (defaultValue ? 1.0f : 0.0f),
          valueDefault (defaultValue ? 1.0f : 0.0f)
    {
    }

    bool get() const noexcept { return value.load() >= 0.5f; }

    const juce::NormalisableRange<float>& getNormalisableRange() const override { return range; }

    float getValue() const override             { return value.load(); }
    void  setValue (float newValue) override    { value = newValue >= 0.5f ? 1.0f : 0.0f; }
    float getDefaultValue() const override      { return valueDefault; }
    int   getNumSteps() const override          { return 2; }
    bool  isDiscrete() const override           { return true; }
    bool  isBoolean() const override            { return true; }

    juce::String getText (float v, int) const override { return v >= 0.5f ? TRANS ("On") : TRANS ("Off"); }

    float getValueForText (const juce::String& text) const override
    {
        const auto t = text.trim().toLowerCase();
        if (t == TRANS ("on") || t == TRANS ("yes") || t == TRANS ("true"))   return 1.0f;
        if (t == TRANS ("off") || t == TRANS ("no") || t == TRANS ("false"))  return 0.0f;
        return t.getFloatValue() >= 0.5f ? 1.0f : 0.0f;
    }

private:
    const juce::NormalisableRange<float> range { 0.0f, 1.0f, 1.0f };
    std::atomic<float> value;
    const float valueDefault;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SwitchParameter)
};
