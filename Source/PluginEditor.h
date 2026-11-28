#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include "PluginProcessor.h"
#include "NeonLookAndFeel.h"

/** The CAT AI badge. Click it and a cat programs your synth. */
class CatAIButton : public juce::Button
{
public:
    CatAIButton() : juce::Button ("CAT AI") {}
    void paintButton (juce::Graphics&, bool highlighted, bool down) override;
    float wobble = 0.0f;
};

/** The whole instrument panel, drawn at a fixed 1080 x 680 and scaled by
    the editor around it. */
class OmniPanel : public juce::Component, private juce::Timer
{
public:
    static constexpr int panelW = 1080, panelH = 680;

    explicit OmniPanel (OmniProcessor&);
    ~OmniPanel() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    /** Advances animation and analysis by one frame. Used for screenshots. */
    void advanceFrame() { timerCallback(); }

private:
    void timerCallback() override;
    void updateSpectrum();
    void refreshPresetButtons();
    void showCategoryMenu (int categoryIndex);
    void stepPreset (int delta);

    void drawPanel (juce::Graphics&, juce::Rectangle<int>, const juce::String& title) const;
    void drawHeader (juce::Graphics&) const;
    void drawAtom (juce::Graphics&, juce::Rectangle<float>) const;
    void drawMountains (juce::Graphics&, juce::Rectangle<float>) const;
    void drawPresetStrip (juce::Graphics&, juce::Rectangle<float>) const;
    void drawPolyphony (juce::Graphics&, juce::Rectangle<float>) const;
    void drawSwirl (juce::Graphics&, juce::Rectangle<float>) const;
    void drawLfos (juce::Graphics&, juce::Rectangle<float>) const;
    void drawGeneratorBurst (juce::Graphics&, juce::Rectangle<float>) const;
    void drawSpectralizer (juce::Graphics&, juce::Rectangle<float>) const;
    void drawFooter (juce::Graphics&) const;

    struct Knob
    {
        juce::Slider slider { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::NoTextBox };
        juce::String caption;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };
    Knob& addKnob (const char* paramId, const juce::String& caption, const juce::String& tip);

    struct Toggle
    {
        juce::ToggleButton button;
        std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
    };
    Toggle& addToggle (const juce::String& paramId, const juce::String& text);

    OmniProcessor& proc;
    NeonLookAndFeel lnf;

    std::vector<std::unique_ptr<Knob>> knobs;
    std::vector<std::unique_ptr<Toggle>> toggles;

    std::array<Knob*, 10> bigKnobs {};
    std::array<Knob*, 6>  envKnobs {};
    Knob *quantumKnob = nullptr, *morphKnob = nullptr, *dimensionKnob = nullptr, *volumeKnob = nullptr;
    Toggle *infinityToggle = nullptr, *morphToggle = nullptr, *lsdToggle = nullptr, *syncToggle = nullptr;
    std::array<Toggle*, 7> fxToggles {};
    std::array<std::array<Toggle*, matrix::numTargets>, matrix::numSources> cells {};

    juce::ComboBox generatorBox;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> generatorAttachment;

    juce::OwnedArray<juce::TextButton> categoryButtons;
    juce::TextButton prevButton { "<" }, nextButton { ">" }, badCatButton { "BAD CAT! (undo)" };
    CatAIButton catButton;

    // Layout rectangles for the painted parts
    juce::Rectangle<int> quantumPanel, morphPanel, displayRect, knobRow, dimPanel, fxPanel,
                         lfoPanel, genPanel, envPanel, matrixPanel, spectPanel;
    juce::Rectangle<float> mountainsRect, stripRect;

    // Spectrum analysis
    static constexpr int fftOrder = 11, fftSize = 1 << fftOrder, numBands = 96, historyRows = 26;
    juce::dsp::FFT fft { fftOrder };
    juce::dsp::WindowingFunction<float> window { (size_t) fftSize, juce::dsp::WindowingFunction<float>::hann };
    std::array<float, fftSize * 2> fftData {};
    std::array<float, numBands> bands {};
    std::array<std::array<float, numBands>, historyRows> history {};
    int historyHead = 0;

    double animTime = 0.0;
    int lastPresetCount = -1;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OmniPanel)
};

/** The plugin window: hosts the panel and scales it when you drag the corner. */
class OmniEditor : public juce::AudioProcessorEditor
{
public:
    explicit OmniEditor (OmniProcessor&);
    void resized() override;
    void advanceFrame() { panel.advanceFrame(); }

private:
    OmniProcessor& proc;
    OmniPanel panel;
    juce::TooltipWindow tooltips { this, 600 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OmniEditor)
};
