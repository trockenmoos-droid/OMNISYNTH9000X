#include "NeonLookAndFeel.h"

using namespace juce;

NeonLookAndFeel::NeonLookAndFeel()
{
    setColour (PopupMenu::backgroundColourId,            neon::panel);
    setColour (PopupMenu::textColourId,                  neon::text);
    setColour (PopupMenu::highlightedBackgroundColourId, neon::magenta.withAlpha (0.35f));
    setColour (PopupMenu::highlightedTextColourId,       Colours::white);
    setColour (ComboBox::textColourId,                   neon::text);
    setColour (ComboBox::arrowColourId,                  neon::cyan);
    setColour (Slider::textBoxTextColourId,              neon::text);
    setColour (TooltipWindow::backgroundColourId,        neon::panel);
    setColour (TooltipWindow::textColourId,              neon::text);
    setColour (TooltipWindow::outlineColourId,           neon::magenta);
}

void NeonLookAndFeel::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos,
                                        float start, float end, Slider&)
{
    const auto bounds = Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (3.0f);
    const float r  = jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto  c  = bounds.getCentre();
    const float angle = start + pos * (end - start);

    // Glow
    g.setGradientFill (ColourGradient (neon::shifted (neon::magenta).withAlpha (0.25f), c,
                                       Colours::transparentBlack, c.translated (r * 1.1f, 0), true));
    g.fillEllipse (Rectangle<float> (r * 2.2f, r * 2.2f).withCentre (c));

    // Track
    Path track;
    track.addCentredArc (c.x, c.y, r - 2.0f, r - 2.0f, 0.0f, start, end, true);
    g.setColour (Colour (0xff2a1f45));
    g.strokePath (track, PathStrokeType (3.5f, PathStrokeType::curved, PathStrokeType::rounded));

    // Value arc
    Path arc;
    arc.addCentredArc (c.x, c.y, r - 2.0f, r - 2.0f, 0.0f, start, angle, true);
    g.setGradientFill (ColourGradient (neon::shifted (neon::cyan), c.translated (-r, r),
                                       neon::shifted (neon::magenta), c.translated (r, -r), false));
    g.strokePath (arc, PathStrokeType (3.5f, PathStrokeType::curved, PathStrokeType::rounded));

    // Body
    const float br = r * 0.68f;
    g.setGradientFill (ColourGradient (Colour (0xff4a3a70), c.translated (-br * 0.4f, -br * 0.6f),
                                       Colour (0xff0d0818), c.translated (br * 0.4f, br * 0.8f), true));
    g.fillEllipse (Rectangle<float> (br * 2.0f, br * 2.0f).withCentre (c));
    g.setColour (neon::panelEdge);
    g.drawEllipse (Rectangle<float> (br * 2.0f, br * 2.0f).withCentre (c), 1.0f);

    // Pointer
    const auto tip = c.getPointOnCircumference (br * 0.85f, angle);
    const auto in  = c.getPointOnCircumference (br * 0.25f, angle);
    g.setColour (neon::shifted (neon::magenta).withAlpha (0.4f));
    g.drawLine ({ in, tip }, 5.0f);
    g.setColour (Colours::white);
    g.drawLine ({ in, tip }, 2.0f);
}

void NeonLookAndFeel::drawToggleButton (Graphics& g, ToggleButton& b, bool highlighted, bool)
{
    auto area = b.getLocalBounds().toFloat();
    const bool on = b.getToggleState();

    // Matrix cell style: a little glowing square, no text.
    if (b.getProperties().contains ("cell"))
    {
        auto cell = area.reduced (3.0f);
        const auto hue = (float) (double) b.getProperties()["cell"];
        const auto col = neon::shifted (Colour::fromHSV (hue, 0.85f, 1.0f, 1.0f));
        g.setColour (on ? col.withAlpha (0.25f) : Colour (0xff1c1433));
        g.fillRoundedRectangle (cell.expanded (on ? 2.0f : 0.0f), 3.0f);
        g.setColour (on ? col : Colour (0xff3b2d61).brighter (highlighted ? 0.4f : 0.0f));
        g.fillRoundedRectangle (cell.reduced (on ? 2.0f : 5.0f), 2.0f);
        return;
    }

    // Big pill style (LSD MODE, ON, INFINITY)
    if (b.getProperties().contains ("pill"))
    {
        auto pill = area.reduced (2.0f);
        const auto col = neon::shifted (on ? neon::magenta : neon::panelEdge);
        g.setColour (on ? col.withAlpha (0.3f) : Colour (0xff1a1230));
        g.fillRoundedRectangle (pill, pill.getHeight() * 0.5f);
        g.setColour (on ? col : col.brighter (highlighted ? 0.3f : 0.0f));
        g.drawRoundedRectangle (pill, pill.getHeight() * 0.5f, on ? 2.0f : 1.2f);

        auto dot = pill.removeFromLeft (pill.getHeight()).reduced (pill.getHeight() * 0.25f);
        g.setColour (on ? Colours::white : neon::dim);
        g.fillEllipse (dot);
        g.setColour (on ? Colours::white : neon::text);
        g.setFont (neon::font (jmin (14.0f, pill.getHeight() * 0.55f)));
        g.drawText (b.getButtonText(), pill.withTrimmedRight (6.0f), Justification::centredLeft);
        return;
    }

    // Checkbox list style (Dimensional FX)
    auto box = area.removeFromLeft (area.getHeight()).reduced (4.0f);
    const auto green = neon::shifted (neon::lime);
    g.setColour (on ? green.withAlpha (0.25f) : Colour (0xff1a1230));
    g.fillRoundedRectangle (box, 3.0f);
    g.setColour (on ? green : neon::panelEdge.brighter (highlighted ? 0.4f : 0.0f));
    g.drawRoundedRectangle (box, 3.0f, 1.5f);

    if (on)
    {
        Path tick;
        tick.startNewSubPath (box.getX() + box.getWidth() * 0.2f, box.getCentreY());
        tick.lineTo (box.getX() + box.getWidth() * 0.42f, box.getBottom() - box.getHeight() * 0.22f);
        tick.lineTo (box.getRight() - box.getWidth() * 0.15f, box.getY() + box.getHeight() * 0.2f);
        g.setColour (Colours::white);
        g.strokePath (tick, PathStrokeType (2.2f, PathStrokeType::curved, PathStrokeType::rounded));
    }

    g.setColour (on ? Colours::white : neon::dim);
    g.setFont (neon::font (13.0f, on));
    g.drawText (b.getButtonText(), area.withTrimmedLeft (4.0f), Justification::centredLeft);
}

void NeonLookAndFeel::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.5f);
    const bool on = b.getToggleState();
    const auto accent = neon::shifted (on ? neon::magenta : neon::cyan);

    g.setColour (on ? accent.withAlpha (0.35f) : Colour (0xff160f2b).brighter (highlighted ? 0.15f : 0.0f));
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (accent.withAlpha (on ? 1.0f : (highlighted ? 0.8f : 0.45f)));
    g.drawRoundedRectangle (r, 5.0f, on || down ? 2.0f : 1.2f);
}

void NeonLookAndFeel::drawButtonText (Graphics& g, TextButton& b, bool, bool)
{
    g.setColour (b.getToggleState() ? Colours::white : neon::shifted (neon::cyan).brighter (0.3f));
    g.setFont (neon::font (12.5f));
    g.drawText (b.getButtonText(), b.getLocalBounds().reduced (4, 0), Justification::centred);
}

void NeonLookAndFeel::drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, ComboBox& box)
{
    auto r = Rectangle<float> (0, 0, (float) w, (float) h).reduced (1.5f);
    g.setColour (Colour (0xff160f2b));
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (neon::shifted (neon::cyan).withAlpha (box.isMouseOver (true) ? 0.9f : 0.5f));
    g.drawRoundedRectangle (r, 5.0f, 1.2f);

    Path arrow;
    const float ax = (float) w - 16.0f, ay = (float) h * 0.5f;
    arrow.addTriangle (ax - 5.0f, ay - 3.0f, ax + 5.0f, ay - 3.0f, ax, ay + 4.0f);
    g.setColour (neon::shifted (neon::cyan));
    g.fillPath (arrow);
}

void NeonLookAndFeel::positionComboBoxText (ComboBox& box, Label& label)
{
    label.setBounds (6, 1, box.getWidth() - 30, box.getHeight() - 2);
    label.setFont (getComboBoxFont (box));
}
