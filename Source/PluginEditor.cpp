#include "PluginEditor.h"
#include "Version.h"
#include "Presets.h"

using namespace juce;

namespace
{
    constexpr int W = 1080, H = 680;
    constexpr float twoPi = MathConstants<float>::twoPi;

    Colour rainbow (float t, float alpha = 1.0f)
    {
        // violet -> blue -> cyan -> green -> yellow -> red -> magenta
        const float hue = std::fmod (0.78f - t * 0.86f + 1.0f + neon::hueShift, 1.0f);
        return Colour::fromHSV (hue, 0.9f, 1.0f, alpha);
    }

    String thousands (int v)
    {
        String s (v), out;
        for (int i = 0; i < s.length(); ++i)
        {
            if (i > 0 && (s.length() - i) % 3 == 0) out << ".";
            out << s[i];
        }
        return out;
    }

    void glowText (Graphics& g, const String& t, Rectangle<float> r, Font f, Colour c,
                   Justification j = Justification::centredLeft)
    {
        g.setFont (f);
        g.setColour (c.withAlpha (0.18f));
        for (auto d : { Point<float> (-1.5f, 0), Point<float> (1.5f, 0), Point<float> (0, -1.5f), Point<float> (0, 1.5f) })
            g.drawText (t, r.translated (d.x, d.y), j);
        g.setColour (c);
        g.drawText (t, r, j);
    }
}

//==============================================================================
void CatAIButton::paintButton (Graphics& g, bool highlighted, bool down)
{
    auto r = getLocalBounds().toFloat().reduced (4.0f);
    const auto c = r.getCentre();

    Path burst;
    const int spikes = 14;
    for (int i = 0; i < spikes * 2; ++i)
    {
        const float a = (float) i / (spikes * 2) * twoPi + wobble * 0.05f;
        const float rad = (i % 2 == 0 ? 1.0f : 0.78f);
        const auto pt = Point<float> (c.x + std::cos (a) * r.getWidth() * 0.5f * rad,
                                      c.y + std::sin (a) * r.getHeight() * 0.5f * rad);
        if (i == 0) burst.startNewSubPath (pt); else burst.lineTo (pt);
    }
    burst.closeSubPath();

    const auto yellow = neon::shifted (neon::yellow);
    g.setColour (yellow.withAlpha (0.25f));
    g.strokePath (burst, PathStrokeType (6.0f));
    g.setColour (down ? yellow.darker (0.2f) : (highlighted ? yellow.brighter (0.3f) : yellow));
    g.fillPath (burst);
    g.setColour (Colours::black);
    g.strokePath (burst, PathStrokeType (1.5f));

    Graphics::ScopedSaveState ss (g);
    g.addTransform (AffineTransform::rotation (-0.14f + std::sin (wobble) * 0.03f, c.x, c.y));
    g.setColour (Colours::black);
    g.setFont (neon::font (13.0f, true, true));
    g.drawText ("NOW WITH", r.withHeight (r.getHeight() * 0.47f), Justification::centredBottom);
    g.setFont (neon::font (21.0f, true, true));
    g.drawText ("CAT AI!", r.withTrimmedTop (r.getHeight() * 0.47f), Justification::centredTop);
}

//==============================================================================
OmniPanel::Knob& OmniPanel::addKnob (const char* paramId, const String& caption, const String& tip)
{
    auto k = std::make_unique<Knob>();
    k->caption = caption;
    k->slider.setTooltip (tip);
    k->slider.setPopupDisplayEnabled (true, true, this);
    addAndMakeVisible (k->slider);
    k->attachment = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, paramId, k->slider);
    knobs.push_back (std::move (k));
    return *knobs.back();
}

OmniPanel::Toggle& OmniPanel::addToggle (const String& paramId, const String& text)
{
    auto t = std::make_unique<Toggle>();
    t->button.setButtonText (text);
    addAndMakeVisible (t->button);
    t->attachment = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, paramId, t->button);
    toggles.push_back (std::move (t));
    return *toggles.back();
}

OmniPanel::OmniPanel (OmniProcessor& p)
    : proc (p)
{
    setLookAndFeel (&lnf);

    // The big row. Tooltips tell the truth; the captions do not.
    struct K { const char* id; const char* cap; const char* tip; };
    const K row[] {
        { ids::chaos,       "CHAOS",        "Random-walk drift of pitch and filter, per voice" },
        { ids::glitch,      "GLITCH",       "Bit-crush, sample-rate reduction and tempo-synced stutter" },
        { ids::spread,      "SPREAD",       "Unison detune and stereo width" },
        { ids::mojo,        "MOJO",         "Saturation before the filter" },
        { ids::bpm,         "BPM",          "Tempo for LFOs, stutter, Psycho-Panner and Time Travel Delay" },
        { ids::antiReality, "ANTI-REALITY", "Ring modulation into a sine wavefolder" },
        { ids::density,     "DENSITY",      "Unison oscillators per note (1-7)" },
        { ids::brainwave,   "BRAINWAVE",    "LFO A (one cycle per beat) onto the filter cutoff" },
        { ids::frequency,   "FREQUENCY",    "Low-pass filter cutoff" },
        { ids::selfLoop,    "SELF-LOOP",    "Filter resonance: rings sharply near the top, but always keeps some damping (no self-oscillation)" },
    };
    for (size_t i = 0; i < std::size (row); ++i)
        bigKnobs[i] = &addKnob (row[i].id, row[i].cap, row[i].tip);

    envKnobs[0] = &addKnob (ids::attack,  "ATK", "Envelope attack");
    envKnobs[1] = &addKnob (ids::decay,   "DEC", "Envelope decay");
    envKnobs[2] = &addKnob (ids::sustain, "SUS", "Envelope sustain level");
    envKnobs[3] = &addKnob (ids::release, "REL", "Envelope release");
    envKnobs[4] = &addKnob (ids::filterEnv, "FLT ENV", "Envelope onto the filter cutoff, up to 4 octaves either way");
    envKnobs[5] = &addKnob (ids::glide,     "WARP",       "Glide: notes slide in from the previous one");
    envKnobs[4]->slider.setDoubleClickReturnValue (true, 0.0);

    quantumKnob   = &addKnob (ids::quantum,   "AMOUNT",    "Random detune and phase for each new note");
    morphKnob     = &addKnob (ids::morph,     "MORPH",     "Wave shape. Analog Morph: sine > triangle > saw > square");
    dimensionKnob = &addKnob (ids::dimension, "DIMENSION", "Wet amount of all Dimensional FX");
    volumeKnob    = &addKnob (ids::volume,    "VOLUME",    "Output level (there is a soft ceiling, for the neighbours)");

    infinityToggle = &addToggle (ids::infinity,  "INFINITY");
    morphToggle    = &addToggle (ids::morphAuto, "ON");
    lsdToggle      = &addToggle (ids::lsd,       "BUILT-IN LSD MODE");
    syncToggle     = &addToggle (ids::sync,      "SYNC");
    syncToggle->button.setTooltip ("Follow the host tempo and beat position (the BPM knob is used when the host has none)");
    for (auto* t : { infinityToggle, morphToggle, lsdToggle, syncToggle })
        t->button.getProperties().set ("pill", true);
    infinityToggle->button.setTooltip ("Keeps re-randomising the detune while notes play");
    morphToggle->button.setTooltip ("The AI (a slow sine wave) morphs the wave shape for you");
    lsdToggle->button.setTooltip ("Low-frequency Stochastic Drift: everything wobbles on its own clock");

    for (size_t i = 0; i < fxlist::entries.size(); ++i)
        fxToggles[i] = &addToggle (fxlist::entries[i].id, fxlist::entries[i].label);

    for (int s = 0; s < matrix::numSources; ++s)
        for (int t = 0; t < matrix::numTargets; ++t)
        {
            auto& c = addToggle (matrix::paramId (s, t), {});
            c.button.getProperties().set ("cell", (double) ((s * matrix::numTargets + t) * 0.041f));
            c.button.setTooltip (String (matrix::sourceNames[(size_t) s]) + " > " + matrix::targetNames[(size_t) t]);
            cells[(size_t) s][(size_t) t] = &c;
        }

    generatorBox.addItemList (generators::names, 1);
    addAndMakeVisible (generatorBox);
    generatorAttachment = std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, ids::generator, generatorBox);

    for (int c = 0; c < presets::categories.size(); ++c)
    {
        auto* b = categoryButtons.add (new TextButton (presets::categories[c]));
        b->setTooltip (String ((int) presets::inCategory (presets::categories[c]).size()) + " presets by trockenmoos");
        b->onClick = [this, c] { showCategoryMenu (c); };
        addAndMakeVisible (b);
    }

    prevButton.setTooltip ("Previous preset");
    nextButton.setTooltip ("Next preset");
    prevButton.onClick = [this] { stepPreset (-1); };
    nextButton.onClick = [this] { stepPreset (+1); };
    badCatButton.setTooltip ("Undo what the cat did");
    badCatButton.onClick = [this] { proc.badCat(); };
    addAndMakeVisible (prevButton);
    addAndMakeVisible (nextButton);
    addChildComponent (badCatButton);

    catButton.setTooltip ("A cat walks across the panel and programs a new sound");
    catButton.onClick = [this] { proc.runCatAI(); };
    addAndMakeVisible (catButton);

    setSize (W, H);
    refreshPresetButtons();
    startTimerHz (30);
}

OmniPanel::~OmniPanel()
{
    stopTimer();
    neon::hueShift = 0.0f;
    setLookAndFeel (nullptr);
}

//==============================================================================
void OmniPanel::resized()
{
    catButton.setBounds (884, 4, 184, 80);
    lsdToggle->button.setBounds (648, 50, 214, 28);

    // Category row
    // Eight equal buttons, and a wider one for the other dimension.
    for (int i = 0; i < categoryButtons.size(); ++i)
        categoryButtons[i]->setBounds (16 + i * 110, 90, i < 8 ? 104 : 1064 - (16 + 8 * 110), 26);

    quantumPanel = { 16, 124, 160, 210 };
    morphPanel   = { 16, 342, 160, 102 };
    displayRect  = { 186, 124, 670, 214 };
    knobRow      = { 186, 344, 670, 100 };
    dimPanel     = { 866, 124, 198, 120 };
    fxPanel      = { 866, 252, 198, 192 };
    lfoPanel     = { 16, 452, 164, 160 };
    genPanel     = { 188, 452, 168, 160 };
    envPanel     = { 364, 452, 250, 160 };
    matrixPanel  = { 622, 452, 234, 160 };
    spectPanel   = { 866, 452, 198, 160 };

    auto disp = displayRect.toFloat().reduced (6.0f);
    disp.removeFromRight (176.0f);
    stripRect = disp.removeFromBottom (26.0f);
    mountainsRect = disp.withTrimmedBottom (2.0f);

    const auto strip = stripRect.toNearestInt();
    prevButton.setBounds (strip.getX() + 2, strip.getY() + 2, 24, 22);
    nextButton.setBounds (strip.getX() + 28, strip.getY() + 2, 24, 22);
    badCatButton.setBounds (strip.getRight() - 126, strip.getY() + 2, 124, 22);

    quantumKnob->slider.setBounds (quantumPanel.getX() + 6, quantumPanel.getY() + 140, 52, 52);
    infinityToggle->button.setBounds (quantumPanel.getX() + 62, quantumPanel.getY() + 152, 92, 28);

    morphKnob->slider.setBounds (morphPanel.getX() + 10, morphPanel.getY() + 26, 56, 56);
    morphToggle->button.setBounds (morphPanel.getX() + 78, morphPanel.getY() + 40, 70, 28);

    const int kw = knobRow.getWidth() / 10;
    for (int i = 0; i < 10; ++i)
        bigKnobs[(size_t) i]->slider.setBounds (knobRow.getX() + i * kw + (kw - 56) / 2, knobRow.getY() + 10, 56, 56);

    dimensionKnob->slider.setBounds (dimPanel.getX() + 124, dimPanel.getY() + 32, 60, 60);
    for (size_t i = 0; i < fxToggles.size(); ++i)
        fxToggles[i]->button.setBounds (fxPanel.getX() + 8, fxPanel.getY() + 8 + (int) i * 25, fxPanel.getWidth() - 14, 25);

    syncToggle->button.setBounds (lfoPanel.getRight() - 72, lfoPanel.getY() + 5, 66, 22);

    generatorBox.setBounds (genPanel.getX() + 8, genPanel.getBottom() - 34, genPanel.getWidth() - 16, 26);

    const int ew = (envPanel.getWidth() - 12) / 6;
    for (int i = 0; i < 6; ++i)
        envKnobs[(size_t) i]->slider.setBounds (envPanel.getX() + 6 + i * ew + (ew - 38) / 2, envPanel.getY() + 88, 38, 38);

    for (int s = 0; s < matrix::numSources; ++s)
        for (int t = 0; t < matrix::numTargets; ++t)
            cells[(size_t) s][(size_t) t]->button.setBounds (matrixPanel.getX() + 48 + t * 30,
                                                             matrixPanel.getY() + 40 + s * 28, 30, 28);

    volumeKnob->slider.setBounds (spectPanel.getRight() - 58, spectPanel.getY() + 52, 50, 50);
}

//==============================================================================
void OmniPanel::timerCallback()
{
    animTime += 1.0 / 30.0;
    catButton.wobble = (float) animTime * 3.0f;

    const bool lsd = lsdToggle->button.getToggleState();
    if (lsd)
        neon::hueShift = std::fmod (neon::hueShift + 0.006f, 1.0f);
    else
        neon::hueShift = 0.0f;

    updateSpectrum();

    if (const int pc = proc.presetChangeCount.load(); pc != lastPresetCount)
    {
        lastPresetCount = pc;
        refreshPresetButtons();
    }

    if (lsd)
    {
        repaint();
        return;
    }

    for (auto r : { quantumPanel, displayRect, dimPanel, lfoPanel, genPanel, spectPanel })
        repaint (r);
    catButton.repaint();
}

void OmniPanel::refreshPresetButtons()
{
    const int cur = proc.getCurrentProgram();
    const auto& list = presets::all();
    const auto curCat = (! proc.catPatch && juce::isPositiveAndBelow (cur, (int) list.size()))
                          ? list[(size_t) cur].category : String();

    for (int i = 0; i < categoryButtons.size(); ++i)
        categoryButtons[i]->setToggleState (presets::categories[i] == curCat, dontSendNotification);

    badCatButton.setVisible (proc.canUndoCat());
    repaint();
}

void OmniPanel::showCategoryMenu (int c)
{
    const auto& list = presets::all();
    const int cur = proc.catPatch ? -1 : proc.getCurrentProgram();

    PopupMenu m;
    m.addSectionHeader (presets::categories[c] + "  -  by trockenmoos");
    for (int idx : presets::inCategory (presets::categories[c]))
        m.addItem (idx + 1, list[(size_t) idx].name, true, idx == cur);

    m.showMenuAsync (PopupMenu::Options().withTargetComponent (categoryButtons[c]).withMinimumWidth (220),
                     [safe = Component::SafePointer<OmniPanel> (this)] (int result)
                     {
                         if (safe != nullptr && result > 0)
                             safe->proc.setCurrentProgram (result - 1);
                     });
}

void OmniPanel::stepPreset (int delta)
{
    const int n = proc.getNumPrograms();
    proc.setCurrentProgram ((proc.getCurrentProgram() + delta + n) % n);
}

void OmniPanel::updateSpectrum()
{
    const int w = proc.scopeWrite.load();
    for (int i = 0; i < fftSize; ++i)
        fftData[(size_t) i] = proc.scope[(size_t) ((w - fftSize + i) & (OmniProcessor::scopeSize - 1))];
    std::fill (fftData.begin() + fftSize, fftData.end(), 0.0f);

    window.multiplyWithWindowingTable (fftData.data(), (size_t) fftSize);
    fft.performFrequencyOnlyForwardTransform (fftData.data());

    const double sr = proc.getSampleRate() > 0.0 ? proc.getSampleRate() : 48000.0;
    for (int b = 0; b < numBands; ++b)
    {
        const double f0 = 30.0 * std::pow (600.0, (double) b / numBands);
        const double f1 = 30.0 * std::pow (600.0, (double) (b + 1) / numBands);
        const int i0 = jlimit (1, fftSize / 2 - 1, (int) (f0 * fftSize / sr));
        const int i1 = jlimit (i0, fftSize / 2 - 1, (int) (f1 * fftSize / sr));
        float m = 0.0f;
        for (int i = i0; i <= i1; ++i) m = jmax (m, fftData[(size_t) i]);

        const float db = Decibels::gainToDecibels (m / (fftSize * 0.25f), -100.0f);
        const float lin = jlimit (0.0f, 1.0f, jmap (db, -84.0f, -12.0f, 0.0f, 1.0f));
        const float level = lin * lin;   // peakier mountains
        bands[(size_t) b] = jmax (level, bands[(size_t) b] * 0.82f);
    }

    historyHead = (historyHead + 1) % historyRows;
    history[(size_t) historyHead] = bands;
}

//==============================================================================
void OmniPanel::drawPanel (Graphics& g, Rectangle<int> r, const String& title) const
{
    auto f = r.toFloat();
    g.setColour (neon::panel.withAlpha (0.92f));
    g.fillRoundedRectangle (f, 8.0f);
    g.setColour (neon::shifted (neon::magenta).withAlpha (0.12f));
    g.drawRoundedRectangle (f.expanded (1.5f), 9.0f, 3.0f);
    g.setColour (neon::panelEdge);
    g.drawRoundedRectangle (f, 8.0f, 1.2f);

    if (title.isNotEmpty())
    {
        g.setColour (neon::text);
        g.setFont (neon::font (13.5f));
        const float th = title.containsChar ('\n') ? 34.0f : 18.0f;
        g.drawFittedText (title, f.reduced (10.0f, 4.0f).removeFromTop (th).toNearestInt(), Justification::centredLeft, 2);
    }
}

void OmniPanel::drawHeader (Graphics& g) const
{
    // Title
    auto titleArea = Rectangle<float> (16.0f, 2.0f, 640.0f, 54.0f);
    const auto titleFont = neon::font (46.0f, true, true);
    g.setFont (titleFont);
    g.setColour (neon::shifted (neon::magenta).withAlpha (0.25f));
    for (int d = 1; d <= 3; ++d)
        g.drawText ("OMNISYNTH 9000", titleArea.translated ((float) d, (float) d), Justification::centredLeft);
    g.setGradientFill (ColourGradient (neon::shifted (neon::cyan), titleArea.getX(), titleArea.getY(),
                                       neon::shifted (neon::magenta), titleArea.getX() + 420.0f, titleArea.getBottom(), false));
    g.drawText ("OMNISYNTH 9000", titleArea, Justification::centredLeft);

    const float tw = GlyphArrangement::getStringWidth (titleFont, "OMNISYNTH 9000 ");
    auto xArea = titleArea.withX (titleArea.getX() + tw).withWidth (80.0f).translated (0, -4.0f);
    g.setFont (neon::font (60.0f, true, true));
    g.setColour (neon::shifted (neon::pink).withAlpha (0.3f));
    g.drawText ("X", xArea.translated (3, 3), Justification::centredLeft);
    g.setColour (neon::shifted (neon::magenta));
    g.drawText ("X", xArea, Justification::centredLeft);

    g.setGradientFill (ColourGradient (neon::shifted (neon::lime), 20.0f, 0, neon::shifted (neon::yellow), 560.0f, 0, false));
    g.setFont (neon::font (15.5f, true, true));
    g.drawText ("THE QUANTUM AI GRANULAR HARMONIC ASTRO SYNTHESIZER", Rectangle<float> (20.0f, 56.0f, 620.0f, 22.0f),
                Justification::centredLeft);

    // Version badge
    {
        auto badge = Rectangle<float> (478.0f, 58.0f, 158.0f, 18.0f);
        g.setColour (neon::shifted (neon::cyan).withAlpha (0.15f));
        g.fillRoundedRectangle (badge, 9.0f);
        g.setColour (neon::shifted (neon::cyan).withAlpha (0.7f));
        g.drawRoundedRectangle (badge, 9.0f, 1.0f);
        g.setColour (neon::text);
        g.setFont (neon::font (10.5f));
        g.drawText ("v" OMNI_VERSION "  |  by trockenmoos", badge, Justification::centred);
    }

    glowText (g, "Not a Synth. A Lifestyle!", { 648.0f, 10.0f, 236.0f, 34.0f },
              neon::font (21.0f, true, true), neon::shifted (neon::pink));
}

void OmniPanel::drawAtom (Graphics& g, Rectangle<float> r) const
{
    const auto c = r.getCentre();
    const float rx = r.getWidth() * 0.42f, ry = r.getHeight() * 0.18f;
    const float q = (float) proc.apvts.getRawParameterValue (ids::quantum)->load();
    const bool inf = infinityToggle->button.getToggleState();
    const float t = (float) animTime * (0.6f + q * 3.0f);

    g.setGradientFill (ColourGradient (neon::shifted (neon::cyan).withAlpha (0.35f), c,
                                       Colours::transparentBlack, c.translated (rx, 0), true));
    g.fillEllipse (Rectangle<float> (rx * 2.0f, rx * 2.0f).withCentre (c));

    for (int k = 0; k < 3; ++k)
    {
        const float rot = (float) k * MathConstants<float>::pi / 3.0f + t * 0.15f;
        const auto tf = AffineTransform::rotation (rot, c.x, c.y);
        Path orbit;
        orbit.addEllipse (c.x - rx, c.y - ry, rx * 2.0f, ry * 2.0f);
        g.setColour (neon::shifted (neon::magenta).withAlpha (0.8f));
        g.strokePath (orbit, PathStrokeType (1.6f), tf);

        float a = t * (1.3f + 0.4f * (float) k) + (float) k * 2.0f;
        if (inf) a += Random::getSystemRandom().nextFloat() * q;   // quantum tunnelling
        auto e = Point<float> (c.x + std::cos (a) * rx, c.y + std::sin (a) * ry).transformedBy (tf);
        g.setColour (Colours::white);
        g.fillEllipse (Rectangle<float> (5.0f, 5.0f).withCentre (e));
        g.setColour (neon::shifted (neon::cyan).withAlpha (0.4f));
        g.fillEllipse (Rectangle<float> (11.0f, 11.0f).withCentre (e));
    }

    g.setGradientFill (ColourGradient (Colours::white, c, neon::shifted (neon::cyan).withAlpha (0.0f),
                                       c.translated (12.0f, 0), true));
    g.fillEllipse (Rectangle<float> (24.0f, 24.0f).withCentre (c));
}

void OmniPanel::drawMountains (Graphics& g, Rectangle<float> r) const
{
    g.setColour (Colour (0xff07040f));
    g.fillRoundedRectangle (r, 6.0f);

    Graphics::ScopedSaveState ss (g);
    g.reduceClipRegion (r.toNearestInt());

    // Stars
    Random rnd (42);
    for (int i = 0; i < 90; ++i)
    {
        const float x = r.getX() + rnd.nextFloat() * r.getWidth();
        const float y = r.getY() + rnd.nextFloat() * r.getHeight() * 0.6f;
        const float tw = 0.4f + 0.6f * std::abs (std::sin ((float) animTime * (0.5f + rnd.nextFloat() * 2.0f) + (float) i));
        g.setColour (Colours::white.withAlpha (0.15f + 0.5f * tw * rnd.nextFloat()));
        g.fillEllipse (x, y, 1.6f, 1.6f);
    }

    // Perspective floor grid
    g.setColour (neon::shifted (neon::cyan).withAlpha (0.12f));
    const float horizon = r.getY() + r.getHeight() * 0.28f;
    for (int i = 0; i <= 12; ++i)
    {
        const float fx = r.getX() + r.getWidth() * (float) i / 12.0f;
        g.drawLine (r.getCentreX() + (fx - r.getCentreX()) * 0.25f, horizon, fx, r.getBottom(), 1.0f);
    }
    for (int i = 0; i < 8; ++i)
    {
        const float d = std::pow ((float) i / 7.0f, 1.6f);
        const float y = horizon + d * (r.getBottom() - horizon);
        g.drawHorizontalLine ((int) y, r.getX(), r.getRight());
    }

    // The spectral mountain range, oldest at the back
    for (int k = 0; k < historyRows; ++k)
    {
        const auto& row = history[(size_t) ((historyHead + 1 + k) % historyRows)];
        const float d = (float) k / (float) (historyRows - 1);
        const float baseY = horizon + d * (r.getBottom() - horizon - 6.0f);
        const float inset = (1.0f - d) * r.getWidth() * 0.18f;
        const float left = r.getX() + inset, width = r.getWidth() - 2.0f * inset;
        const float amp = r.getHeight() * (0.22f + 0.38f * d);

        Path p;
        p.startNewSubPath (left, baseY);
        for (int b = 0; b < numBands; ++b)
            p.lineTo (left + width * (float) b / (numBands - 1), baseY - row[(size_t) b] * amp);
        p.lineTo (left + width, baseY);

        Path filled (p);
        filled.closeSubPath();

        ColourGradient grad (rainbow (0.0f, 0.08f + 0.5f * d), left, 0, rainbow (1.0f, 0.08f + 0.5f * d), left + width, 0, false);
        for (float t : { 0.2f, 0.4f, 0.6f, 0.8f })
            grad.addColour (t, rainbow (t, 0.08f + 0.5f * d));
        g.setGradientFill (grad);
        g.fillPath (filled);

        ColourGradient line (grad);
        line.multiplyOpacity (1.8f);
        g.setGradientFill (line);
        g.strokePath (p, PathStrokeType (0.6f + 1.2f * d));
    }

}

void OmniPanel::drawPresetStrip (Graphics& g, Rectangle<float> r) const
{
    g.setColour (Colour (0xff0e0820));
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (neon::panelEdge);
    g.drawRoundedRectangle (r, 5.0f, 1.0f);

    auto text = r.withTrimmedLeft (60.0f).withTrimmedRight (proc.canUndoCat() ? 132.0f : 8.0f);
    const auto& list = presets::all();
    const int cur = proc.getCurrentProgram();

    if (proc.catPatch)
    {
        g.setColour (neon::shifted (neon::yellow));
        g.setFont (neon::font (12.5f, true, true));
        g.drawText (proc.statusText, text, Justification::centredLeft);
        return;
    }

    if (! isPositiveAndBelow (cur, (int) list.size()))
        return;

    const auto& p = list[(size_t) cur];
    const auto nameFont = neon::font (13.5f);
    g.setFont (nameFont);
    g.setColour (Colours::white);
    g.drawText (p.name, text, Justification::centredLeft);

    const float nw = GlyphArrangement::getStringWidth (nameFont, p.name) + 10.0f;
    g.setFont (neon::font (11.0f, false));
    g.setColour (neon::dim);
    g.drawText (p.category + "  |  by " + p.author, text.withTrimmedLeft (nw), Justification::centredLeft);

    g.setColour (neon::dim.withAlpha (0.7f));
    g.drawText (String (cur + 1) + " / " + String ((int) list.size()), text, Justification::centredRight);
}

void OmniPanel::drawPolyphony (Graphics& g, Rectangle<float> r) const
{
    const double align = OmniProcessor::jupiterAlignment();
    const int today = jmax (OmniProcessor::numVoices, (int) std::round (96000.0 * align));

    glowText (g, "96.000", r.removeFromTop (44.0f).translated (0, 6.0f), neon::font (40.0f), neon::shifted (neon::lime),
              Justification::centred);
    glowText (g, "POLYPHONY!!!", r.removeFromTop (26.0f), neon::font (21.0f), neon::shifted (neon::lime), Justification::centred);
    g.setColour (neon::shifted (neon::lime).withAlpha (0.8f));
    g.setFont (neon::font (14.0f, false, true));
    g.drawText ("(maybe)", r.removeFromTop (20.0f), Justification::centred);

    r.removeFromTop (8.0f);
    g.setFont (neon::font (11.5f, false));
    auto line = [&] (const String& label, const String& value, Colour c)
    {
        auto l = r.removeFromTop (17.0f).reduced (8.0f, 0);
        g.setColour (neon::dim);
        g.drawText (label, l, Justification::centredLeft);
        g.setColour (c);
        g.drawText (value, l, Justification::centredRight);
    };
    line ("Jupiter alignment", String (roundToInt (align * 100.0)) + "%", neon::text);
    line ("today's polyphony", thousands (today), neon::text);
    line ("actual polyphony", String (OmniProcessor::numVoices), neon::shifted (neon::yellow));
    line ("playing now", String (proc.activeVoices.load()), neon::shifted (neon::cyan));
    line (proc.followingHost.load() ? "tempo (host)" : "tempo", String (proc.effectiveBpm.load(), 1) + " BPM", neon::text);
}

void OmniPanel::drawSwirl (Graphics& g, Rectangle<float> r) const
{
    const auto c = r.getCentre();
    const float rad = jmin (r.getWidth(), r.getHeight()) * 0.5f;
    const float dim = proc.apvts.getRawParameterValue (ids::dimension)->load();
    const float rot = (float) animTime * (0.3f + dim * 1.8f);

    g.setGradientFill (ColourGradient (neon::shifted (neon::magenta).withAlpha (0.45f), c,
                                       Colours::transparentBlack, c.translated (rad, 0), true));
    g.fillEllipse (Rectangle<float> (rad * 2.0f, rad * 2.0f).withCentre (c));

    for (int arm = 0; arm < 3; ++arm)
        for (int i = 0; i < 70; ++i)
        {
            const float t = (float) i / 70.0f;
            const float a = rot + (float) arm * twoPi / 3.0f + t * 7.0f;
            const float dist = rad * 0.95f * t;
            const auto pt = c.translated (std::cos (a) * dist, std::sin (a) * dist * 0.85f);
            g.setColour (Colour::fromHSV (std::fmod (0.83f - t * 0.35f + neon::hueShift + 1.0f, 1.0f), 0.8f, 1.0f, 0.9f - t * 0.6f));
            const float s = 1.2f + (1.0f - t) * 2.6f;
            g.fillEllipse (Rectangle<float> (s, s).withCentre (pt));
        }

    g.setColour (Colours::white);
    g.fillEllipse (Rectangle<float> (6.0f, 6.0f).withCentre (c));
}

void OmniPanel::drawLfos (Graphics& g, Rectangle<float> r) const
{
    const double pa = proc.lfoPhaseAView.load(), pb = proc.lfoPhaseBView.load();
    const Colour cols[] { neon::cyan, neon::yellow, neon::magenta, neon::lime };
    const float rowH = r.getHeight() / 4.0f;

    for (int k = 0; k < 4; ++k)
    {
        auto row = r.withY (r.getY() + rowH * (float) k).withHeight (rowH).reduced (0, 3.0f);
        Path p;
        for (int i = 0; i <= 60; ++i)
        {
            const float x = (float) i / 60.0f;
            double ph = 0.0;
            float v = 0.0f;
            switch (k)
            {
                case 0: ph = pa + x * 1.5;  v = std::sin (twoPi * (float) ph); break;
                case 1: ph = pb * 4.0 + x * 1.5; { const float f = (float) (ph - std::floor (ph)); v = f < 0.5f ? 4.0f * f - 1.0f : 3.0f - 4.0f * f; } break;
                case 2: ph = pa * 2.0 + x * 3.0; v = std::sin (twoPi * (float) ph) * std::sin (twoPi * (float) (ph * 0.37)); break;
                default:
                {   // sample & hold: one hashed random value per step
                    ph = pb * 16.0 + x * 6.0;
                    const double h = std::sin (std::floor (ph) * 12.9898 + 78.233) * 43758.5453;
                    v = (float) (h - std::floor (h)) * 2.0f - 1.0f;
                } break;
            }
            const auto pt = Point<float> (row.getX() + x * row.getWidth(), row.getCentreY() - v * row.getHeight() * 0.45f);
            if (i == 0) p.startNewSubPath (pt); else p.lineTo (pt);
        }
        const auto col = neon::shifted (cols[k]);
        g.setColour (col.withAlpha (0.25f));
        g.strokePath (p, PathStrokeType (4.0f));
        g.setColour (col);
        g.strokePath (p, PathStrokeType (1.5f));
    }
}

void OmniPanel::drawGeneratorBurst (Graphics& g, Rectangle<float> r) const
{
    const auto c = r.getCentre();
    const float rad = jmin (r.getWidth(), r.getHeight()) * 0.5f;
    const int gen = generatorBox.getSelectedItemIndex();
    const float t = (float) animTime;

    g.setColour (Colour (0xff07040f));
    g.fillRoundedRectangle (r, 5.0f);

    Graphics::ScopedSaveState ss (g);
    g.reduceClipRegion (r.toNearestInt());

    Random rnd ((int64) (gen == 1 ? (int) (t * 12.0f) : 7));
    switch (gen)
    {
        case 0:   // Analog Morph: smooth rays
        case 1:   // Infinite Chaos: rays that never agree
            for (int i = 0; i < 64; ++i)
            {
                const float a = (float) i / 64.0f * twoPi + (gen == 0 ? t * 0.3f : 0.0f);
                const float len = rad * (gen == 0 ? 0.6f + 0.35f * std::sin (t * 2.0f + (float) i * 0.7f)
                                                  : 0.2f + rnd.nextFloat() * 1.2f);
                g.setColour (rainbow ((float) i / 64.0f, 0.8f));
                g.drawLine (c.x, c.y, c.x + std::cos (a) * len, c.y + std::sin (a) * len, 1.5f);
            }
            break;

        case 2:   // Quantum Foam: particles
            for (int i = 0; i < 140; ++i)
            {
                const float a = rnd.nextFloat() * twoPi;
                const float d = std::fmod (rnd.nextFloat() + t * (0.1f + rnd.nextFloat() * 0.3f), 1.0f) * rad * 1.3f;
                g.setColour (rainbow (rnd.nextFloat(), 1.0f - d / (rad * 1.3f)));
                g.fillEllipse (Rectangle<float> (2.5f, 2.5f).withCentre (c.translated (std::cos (a) * d, std::sin (a) * d)));
            }
            break;

        default:  // Gravity Well: rings collapsing inwards
            for (int i = 0; i < 9; ++i)
            {
                const float f = 1.0f - std::fmod ((float) i / 9.0f + t * 0.25f, 1.0f);
                g.setColour (rainbow (f, 0.2f + 0.8f * (1.0f - f)));
                g.drawEllipse (Rectangle<float> (rad * 2.4f * f, rad * 1.5f * f).withCentre (c), 1.6f);
            }
            break;
    }

    g.setGradientFill (ColourGradient (Colours::white, c, Colours::transparentWhite, c.translated (14.0f, 0), true));
    g.fillEllipse (Rectangle<float> (28.0f, 28.0f).withCentre (c));
}

void OmniPanel::drawSpectralizer (Graphics& g, Rectangle<float> r) const
{
    g.setColour (Colour (0xff07040f));
    g.fillRoundedRectangle (r, 5.0f);
    const int bars = 32;
    const float bw = r.getWidth() / (float) bars;
    for (int i = 0; i < bars; ++i)
    {
        const float v = bands[(size_t) (i * numBands / bars)];
        const float h = jmax (1.5f, v * (r.getHeight() - 6.0f));
        g.setColour (rainbow ((float) i / bars, 0.9f));
        g.fillRect (r.getX() + i * bw + 1.0f, r.getBottom() - 3.0f - h, bw - 2.0f, h);
    }
}

void OmniPanel::drawFooter (Graphics& g) const
{
    auto r = Rectangle<float> (16.0f, 620.0f, 1048.0f, 54.0f);
    g.setColour (neon::panel.withAlpha (0.8f));
    g.fillRoundedRectangle (r, 8.0f);
    g.setColour (neon::panelEdge);
    g.drawRoundedRectangle (r, 8.0f, 1.0f);

    auto left = r.reduced (14.0f, 6.0f);
    g.setFont (neon::font (12.5f));
    g.setColour (neon::text);
    g.drawText ("Windows 11/10  |  macOS (Universal)  |  Linux (Probably)", left.removeFromTop (20.0f), Justification::centredLeft);
    g.setColour (neon::dim);
    g.setFont (neon::font (11.5f, false));
    g.drawText ("VST3 | AU | LV2 | AAX (in a parallel universe) | your toaster (pending)", left, Justification::centredLeft);

    auto mid = r.withTrimmedLeft (430.0f).withWidth (300.0f);
    glowText (g, "EUR 49.99* until the next Big Bang", mid.removeFromTop (30.0f).translated (0, 4.0f),
              neon::font (15.0f, true, true), neon::shifted (neon::yellow), Justification::centred);
    g.setColour (neon::dim);
    g.setFont (neon::font (11.0f, false, true));
    g.drawText ("*actually free. Not compatible with reality.", mid, Justification::centred);

    auto right = r.withTrimmedLeft (740.0f).reduced (8.0f, 0);
    glowText (g, "Because you deserve better!", right.withTrimmedRight (26.0f), neon::font (18.0f, true, true),
              neon::shifted (neon::yellow), Justification::centredRight);

    // A heart, drawn by hand because fonts cannot be trusted with love.
    const auto hc = Point<float> (right.getRight() - 10.0f, right.getCentreY());
    Path heart;
    heart.startNewSubPath (hc.x, hc.y + 7.0f);
    heart.cubicTo (hc.x - 12.0f, hc.y - 2.0f, hc.x - 6.0f, hc.y - 11.0f, hc.x, hc.y - 4.0f);
    heart.cubicTo (hc.x + 6.0f, hc.y - 11.0f, hc.x + 12.0f, hc.y - 2.0f, hc.x, hc.y + 7.0f);
    g.setColour (neon::shifted (neon::pink));
    g.strokePath (heart, PathStrokeType (2.0f));
}

//==============================================================================
void OmniPanel::paint (Graphics& g)
{
    // Deep-space background
    g.setGradientFill (ColourGradient (Colour (0xff1a0b33), 0, 0, Colour (0xff05030b), (float) W, (float) H, false));
    g.fillAll();
    g.setGradientFill (ColourGradient (neon::shifted (neon::magenta).withAlpha (0.12f), (float) W * 0.8f, 40.0f,
                                       Colours::transparentBlack, (float) W * 0.8f, 360.0f, true));
    g.fillAll();

    drawHeader (g);

    drawPanel (g, quantumPanel, "QUANTUM\nRANDOMIZER");
    drawAtom (g, quantumPanel.toFloat().reduced (10.0f).withTrimmedTop (34.0f).withHeight (100.0f));

    drawPanel (g, morphPanel, "AI MORPH");

    drawPanel (g, displayRect, {});
    drawPolyphony (g, displayRect.toFloat().reduced (6.0f).removeFromRight (176.0f));
    drawMountains (g, mountainsRect);
    drawPresetStrip (g, stripRect);

    drawPanel (g, knobRow, {});
    g.setFont (neon::font (11.0f));
    for (auto* k : bigKnobs)
    {
        g.setColour (neon::text);
        g.drawText (k->caption, k->slider.getBounds().translated (0, 58).withHeight (16).expanded (10, 0),
                    Justification::centred);
    }

    drawPanel (g, dimPanel, "DIMENSIONAL FX");
    drawSwirl (g, dimPanel.toFloat().withTrimmedTop (24.0f).withWidth (116.0f).reduced (8.0f));
    g.setFont (neon::font (10.5f));
    g.setColour (neon::text);
    g.drawText ("DIMENSION", dimensionKnob->slider.getBounds().translated (0, 60).withHeight (14).expanded (10, 0),
                Justification::centred);

    drawPanel (g, fxPanel, {});

    drawPanel (g, lfoPanel, "MULTI-LFO");
    drawLfos (g, lfoPanel.toFloat().reduced (10.0f).withTrimmedTop (18.0f).withTrimmedRight (36.0f));
    {
        auto badge = Rectangle<float> ((float) lfoPanel.getRight() - 40.0f, (float) lfoPanel.getY() + 30.0f, 32.0f, 26.0f);
        g.setColour (neon::shifted (neon::magenta).withAlpha (0.3f));
        g.fillRoundedRectangle (badge, 5.0f);
        g.setColour (neon::shifted (neon::magenta));
        g.drawRoundedRectangle (badge, 5.0f, 1.5f);
        g.setColour (Colours::white);
        g.setFont (neon::font (15.0f));
        g.drawText ("4X", badge, Justification::centred);
    }

    drawPanel (g, genPanel, "GENERATOR");
    drawGeneratorBurst (g, genPanel.toFloat().reduced (8.0f).withTrimmedTop (18.0f).withTrimmedBottom (34.0f));

    drawPanel (g, envPanel, "ENVELOPE");
    {
        auto e = envPanel.toFloat().reduced (12.0f).withTrimmedTop (20.0f).withHeight (46.0f);
        auto v = [this] (const char* id) { return proc.apvts.getParameter (id)->getValue(); };
        const float a = 0.05f + v (ids::attack) * 0.25f, d = 0.05f + v (ids::decay) * 0.25f,
                    s = v (ids::sustain), rl = 0.05f + v (ids::release) * 0.25f;
        const float hold = jmax (0.05f, 1.0f - a - d - rl);
        Path env;
        env.startNewSubPath (e.getX(), e.getBottom());
        float x = e.getX() + a * e.getWidth();
        env.lineTo (x, e.getY());
        x += d * e.getWidth();
        env.lineTo (x, e.getBottom() - s * e.getHeight());
        x += hold * e.getWidth();
        env.lineTo (x, e.getBottom() - s * e.getHeight());
        env.lineTo (jmin (e.getRight(), x + rl * e.getWidth()), e.getBottom());
        g.setColour (neon::shifted (neon::cyan).withAlpha (0.25f));
        g.strokePath (env, PathStrokeType (4.0f));
        g.setColour (neon::shifted (neon::cyan));
        g.strokePath (env, PathStrokeType (1.6f));

        g.setFont (neon::font (10.0f));
        g.setColour (neon::text);
        for (auto* k : envKnobs)
            g.drawText (k->caption, k->slider.getBounds().translated (0, 42).withHeight (14).expanded (2, 0),
                        Justification::centred);
    }

    drawPanel (g, matrixPanel, "MOD MATRIX");
    g.setFont (neon::font (9.0f));
    static const char* shortTargets[] { "PITCH", "CUT", "MORPH", "ANTI", "PAN", "MOJO" };
    for (int t = 0; t < matrix::numTargets; ++t)
    {
        g.setColour (neon::dim);
        g.drawText (shortTargets[t], matrixPanel.getX() + 48 + t * 30, matrixPanel.getY() + 24, 30, 14,
                    Justification::centred);
    }
    for (int s = 0; s < matrix::numSources; ++s)
    {
        g.setColour (neon::text);
        g.drawText (matrix::sourceNames[(size_t) s], matrixPanel.getX() + 6, matrixPanel.getY() + 40 + s * 28, 42, 28,
                    Justification::centredLeft);
    }

    drawPanel (g, spectPanel, "SPECTRALIZER");
    drawSpectralizer (g, spectPanel.toFloat().reduced (8.0f).withTrimmedTop (18.0f).withTrimmedRight (56.0f));
    g.setFont (neon::font (10.0f));
    g.setColour (neon::text);
    g.drawText ("VOLUME", volumeKnob->slider.getBounds().translated (0, 50).withHeight (14).expanded (8, 0),
                Justification::centred);

    g.setFont (neon::font (10.5f));
    g.drawText ("AMOUNT", quantumKnob->slider.getBounds().translated (0, 52).withHeight (14).expanded (8, 0),
                Justification::centred);

    drawFooter (g);
}

//==============================================================================
OmniEditor::OmniEditor (OmniProcessor& p)
    : AudioProcessorEditor (p), proc (p), panel (p)
{
    // Read the remembered size first: setting the resize limits below
    // triggers resized(), which would overwrite it.
    const double scale = jlimit (0.7, 1.5, proc.editorScale);

    addAndMakeVisible (panel);

    constexpr double ratio = (double) OmniPanel::panelW / OmniPanel::panelH;
    setResizable (true, true);
    setResizeLimits (roundToInt (OmniPanel::panelW * 0.7), roundToInt (OmniPanel::panelH * 0.7),
                     roundToInt (OmniPanel::panelW * 1.5), roundToInt (OmniPanel::panelH * 1.5));
    if (auto* c = getConstrainer())
        c->setFixedAspectRatio (ratio);

    setSize (roundToInt (OmniPanel::panelW * scale), roundToInt (OmniPanel::panelH * scale));
}

void OmniEditor::resized()
{
    const float scale = (float) getWidth() / (float) OmniPanel::panelW;
    panel.setBounds (0, 0, OmniPanel::panelW, OmniPanel::panelH);
    panel.setTransform (AffineTransform::scale (scale));
    proc.editorScale = scale;
}
