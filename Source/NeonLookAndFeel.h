#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace neon
{
    inline const juce::Colour bg        { 0xff0a0614 };
    inline const juce::Colour panel     { 0xff140c26 };
    inline const juce::Colour panelEdge { 0xff3a2a66 };
    inline const juce::Colour text      { 0xffe8e0ff };
    inline const juce::Colour dim       { 0xff8a7cb0 };
    inline const juce::Colour magenta   { 0xffff3df2 };
    inline const juce::Colour cyan      { 0xff2ef2ff };
    inline const juce::Colour lime      { 0xff7dff3a };
    inline const juce::Colour yellow    { 0xfffff23a };
    inline const juce::Colour pink      { 0xffff5fa8 };

    /** Global hue rotation, nudged forward by the editor while LSD MODE is on. */
    inline float hueShift = 0.0f;

    inline juce::Colour shifted (juce::Colour c)
    {
        if (hueShift == 0.0f) return c;
        return c.withHue (std::fmod (c.getHue() + hueShift, 1.0f));
    }

    inline juce::Font font (float size, bool bold = true, bool italic = false)
    {
        int style = juce::Font::plain;
        if (bold)   style |= juce::Font::bold;
        if (italic) style |= juce::Font::italic;
        return juce::Font (juce::FontOptions (size, style));
    }
}

class NeonLookAndFeel : public juce::LookAndFeel_V4
{
public:
    NeonLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h, float pos,
                           float startAngle, float endAngle, juce::Slider&) override;

    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool highlighted, bool down) override;

    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&,
                               bool highlighted, bool down) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool highlighted, bool down) override;

    void drawComboBox (juce::Graphics&, int w, int h, bool down, int bx, int by, int bw, int bh,
                       juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override { return neon::font (12.5f); }
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;

    juce::Font getPopupMenuFont() override { return neon::font (14.0f, false); }
};
