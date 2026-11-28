#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Presets.h"

using APVTS = juce::AudioProcessorValueTreeState;

//==============================================================================
APVTS::ParameterLayout OmniProcessor::createLayout()
{
    APVTS::ParameterLayout layout;
    using PID = juce::ParameterID;

    auto addFloat = [&] (const char* id, const char* name, juce::NormalisableRange<float> r, float def,
                         const char* unit = "")
    {
        layout.add (std::make_unique<juce::AudioParameterFloat> (PID { id, 1 }, name, r, def,
                        juce::AudioParameterFloatAttributes().withLabel (unit)));
    };
    auto add01 = [&] (const char* id, const char* name, float def) { addFloat (id, name, { 0.0f, 1.0f }, def); };
    auto addBool = [&] (const char* id, const char* name, bool def)
    {
        layout.add (std::make_unique<juce::AudioParameterBool> (PID { id, 1 }, name, def));
    };
    auto skewed = [] (float lo, float hi, float centre)
    {
        juce::NormalisableRange<float> r (lo, hi);
        r.setSkewForCentre (centre);
        return r;
    };

    layout.add (std::make_unique<juce::AudioParameterChoice> (PID { ids::generator, 1 }, "Generator",
                                                              generators::names, 0));
    add01   (ids::morph,     "AI Morph",            0.35f);
    addBool (ids::morphAuto, "AI Morph On",         false);
    add01   (ids::quantum,   "Quantum Randomizer",  0.2f);
    addBool (ids::infinity,  "Infinity",            false);

    add01 (ids::chaos,       "Chaos",        0.1f);
    add01 (ids::glitch,      "Glitch",       0.0f);
    add01 (ids::spread,      "Spread",       0.35f);
    add01 (ids::mojo,        "Mojo",         0.2f);
    addFloat (ids::bpm,      "BPM",          { 20.0f, 300.0f, 0.1f }, 128.0f, "bpm");
    add01 (ids::antiReality, "Anti-Reality", 0.0f);
    layout.add (std::make_unique<juce::AudioParameterInt> (PID { ids::density, 1 }, "Density", 1, 7, 3));
    add01 (ids::brainwave,   "Brainwave",    0.1f);
    addFloat (ids::frequency, "Frequency",   skewed (40.0f, 18000.0f, 1500.0f), 6000.0f, "Hz");
    add01 (ids::selfLoop,    "Self-Loop",    0.2f);

    addFloat (ids::attack,  "Attack",  skewed (0.001f, 5.0f, 0.3f),  0.01f, "s");
    addFloat (ids::decay,   "Decay",   skewed (0.01f,  5.0f, 0.6f),  0.5f,  "s");
    add01    (ids::sustain, "Sustain", 0.75f);
    addFloat (ids::release, "Release", skewed (0.01f,  8.0f, 0.8f),  0.5f,  "s");
    addFloat (ids::filterEnv, "Filter Env", { -1.0f, 1.0f }, 0.0f);
    add01    (ids::glide,     "Warp (Glide)", 0.0f);

    for (const auto& e : fxlist::entries)
        addBool (e.id, e.label, false);
    add01 (ids::dimension, "Dimension", 0.5f);

    addBool  (ids::lsd,    "LSD Mode", false);
    addFloat (ids::volume, "Volume", { -48.0f, 6.0f, 0.1f }, -6.0f, "dB");
    addBool  (ids::sync,   "Host Sync", true);

    for (int s = 0; s < matrix::numSources; ++s)
        for (int t = 0; t < matrix::numTargets; ++t)
        {
            const auto name = juce::String (matrix::sourceNames[(size_t) s]) + " > " + matrix::targetNames[(size_t) t];
            layout.add (std::make_unique<juce::AudioParameterBool> (PID { matrix::paramId (s, t), 1 }, name, false));
        }

    return layout;
}

//==============================================================================
OmniProcessor::OmniProcessor()
    : juce::AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "OMNISYNTH", createLayout())
{
    for (auto* param : getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (param))
            values[rp->getParameterID()] = apvts.getRawParameterValue (rp->getParameterID());

    for (int s = 0; s < matrix::numSources; ++s)
        for (int t = 0; t < matrix::numTargets; ++t)
            mxValues[(size_t) s][(size_t) t] = apvts.getRawParameterValue (matrix::paramId (s, t));

    for (int i = 0; i < numVoices; ++i)
        synth.addVoice (new OmniVoice (shared, lastNoteHz));
    synth.addSound (new OmniSound());
    synth.setNoteStealingEnabled (true);

    catRng.setSeedRandomly();
}

bool OmniProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void OmniProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr = sampleRate;
    synth.setCurrentPlaybackSampleRate (sampleRate);
    fx.prepare (sampleRate, samplesPerBlock);
    gain.reset (sampleRate, 0.05);
    gain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (p (ids::volume)));
    dcXL = dcYL = dcXR = dcYR = 0.0f;
}

void OmniProcessor::gatherShared()
{
    auto& s = shared;
    s.generator   = (int) p (ids::generator);
    s.morph       = p (ids::morph);
    s.morphAuto   = p (ids::morphAuto) > 0.5f;
    s.quantum     = p (ids::quantum);
    s.infinity    = p (ids::infinity) > 0.5f;
    s.chaos       = p (ids::chaos);
    s.spread      = p (ids::spread);
    s.mojo        = p (ids::mojo);
    s.antiReality = p (ids::antiReality);
    s.density     = (int) p (ids::density);
    s.brainwave   = p (ids::brainwave);
    s.frequency   = p (ids::frequency);
    s.selfLoop    = p (ids::selfLoop);
    s.attack      = p (ids::attack);
    s.decay       = p (ids::decay);
    s.sustain     = p (ids::sustain);
    s.release     = p (ids::release);
    s.filterEnv   = p (ids::filterEnv);
    s.glide       = p (ids::glide);
    s.lsd         = p (ids::lsd) > 0.5f;
    s.modWheel    = modWheel;

    for (int a = 0; a < matrix::numSources; ++a)
        for (int t = 0; t < matrix::numTargets; ++t)
            s.mx[a][t] = mxValues[(size_t) a][(size_t) t]->load() > 0.5f;

    const double beatsPerSec = effectiveBpm.load() / 60.0;
    s.lfoPhaseA = lfoPhaseA;  s.lfoIncA = beatsPerSec / sr;          // one cycle per beat
    s.lfoPhaseB = lfoPhaseB;  s.lfoIncB = beatsPerSec / 4.0 / sr;    // one cycle per bar
}

void OmniProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    buffer.clear();

    for (const auto meta : midi)
    {
        const auto m = meta.getMessage();
        if (m.isController() && m.getControllerNumber() == 1)
            modWheel = (float) m.getControllerValue() / 127.0f;
    }

    // LSD: the whole instrument breathes on its own clock.
    const bool lsd = p (ids::lsd) > 0.5f;
    lsdCounter += n;
    if (lsdCounter > (int) (sr * 1.3))
    {
        lsdCounter = 0;
        lsdCutTarget   = (lsdRng.nextFloat() * 2.0f - 1.0f) * 1.5f;
        lsdShiftTarget = (lsdRng.nextFloat() * 2.0f - 1.0f) * 25.0f;
    }
    const float glide = 1.0f - std::exp (-(float) n / (float) (sr * 0.6));
    lsdCut   += (lsdCutTarget - lsdCut) * glide;
    lsdShift += (lsdShiftTarget - lsdShift) * glide;

    // Tempo: the BPM knob, unless HOST SYNC is on and the host knows better.
    // While the host is playing, the LFOs also lock to its beat position.
    float bpm = p (ids::bpm);
    bool host = false;
    if (p (ids::sync) > 0.5f)
        if (auto* ph = getPlayHead())
            if (const auto pos = ph->getPosition())
            {
                if (const auto hb = pos->getBpm(); hb.hasValue() && *hb > 1.0)
                {
                    bpm = (float) *hb;
                    host = true;
                }
                if (const auto ppq = pos->getPpqPosition(); host && ppq.hasValue() && pos->getIsPlaying())
                {
                    lfoPhaseA = *ppq - std::floor (*ppq);
                    lfoPhaseB = *ppq / 4.0 - std::floor (*ppq / 4.0);
                }
            }
    effectiveBpm.store (juce::jlimit (20.0f, 300.0f, bpm));
    followingHost.store (host);

    gatherShared();
    shared.lsdCutoffOct = lsdCut;

    synth.renderNextBlock (buffer, midi, 0, n);

    lfoPhaseA += shared.lfoIncA * n;  lfoPhaseA -= std::floor (lfoPhaseA);
    lfoPhaseB += shared.lfoIncB * n;  lfoPhaseB -= std::floor (lfoPhaseB);
    lfoPhaseAView.store (lfoPhaseA);
    lfoPhaseBView.store (lfoPhaseB);

    fxSettings.time      = p (ids::fxTime)    > 0.5f;
    fxSettings.hole      = p (ids::fxHole)    > 0.5f;
    fxSettings.zombie    = p (ids::fxZombie)  > 0.5f;
    fxSettings.stellar   = p (ids::fxStellar) > 0.5f;
    fxSettings.flanger   = p (ids::fxFlanger) > 0.5f;
    fxSettings.psycho    = p (ids::fxPsycho)  > 0.5f;
    fxSettings.reality   = p (ids::fxReality) > 0.5f;
    fxSettings.dimension = p (ids::dimension);
    fxSettings.glitch    = p (ids::glitch);
    fxSettings.bpm       = effectiveBpm.load();
    fxSettings.lsd       = lsd;
    fxSettings.lsdShiftHz = lsd ? lsdShift : 0.0f;
    fx.process (buffer, fxSettings);

    // Output: volume, DC blocker, and a soft ceiling for the neighbours' sake.
    gain.setTargetValue (juce::Decibels::decibelsToGain (p (ids::volume)));
    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    int w = scopeWrite.load();

    for (int i = 0; i < n; ++i)
    {
        const float g = gain.getNextValue();
        float l = L[i] * g, r = R[i] * g;

        const float yl = l - dcXL + 0.9995f * dcYL;  dcXL = l;  dcYL = yl;
        const float yr = r - dcXR + 0.9995f * dcYR;  dcXR = r;  dcYR = yr;

        l = std::tanh (yl);
        r = std::tanh (yr);
        if (! std::isfinite (l)) l = 0.0f;
        if (! std::isfinite (r)) r = 0.0f;
        L[i] = l;  R[i] = r;

        scope[(size_t) w] = 0.5f * (l + r);
        w = (w + 1) & (scopeSize - 1);
    }
    scopeWrite.store (w);

    int active = 0;
    for (int i = 0; i < synth.getNumVoices(); ++i)
        if (synth.getVoice (i)->isVoiceActive())
            ++active;
    activeVoices.store (active);
}

//==============================================================================
double OmniProcessor::jupiterAlignment (juce::Time when)
{
    // Jupiter's synodic period is about 398.88 days; it was at opposition
    // on 10 January 2026. Fully aligned at opposition, fully confused at
    // conjunction. This is the only scientifically accurate part of the plugin.
    const auto opposition = juce::Time (2026, 0, 10, 0, 0, 0, 0, false);
    const double days = (double) (when - opposition).inDays();
    const double phase = days / 398.88;
    return 0.5 + 0.5 * std::cos (juce::MathConstants<double>::twoPi * phase);
}

juce::String OmniProcessor::runCatAI()
{
    catHistory.push_back ({ apvts.copyState(), currentProgram, statusText, catPatch });
    if (catHistory.size() > 32)
        catHistory.erase (catHistory.begin());

    statusText = presets::catAI (apvts, catRng);
    catPatch = true;
    presetChangeCount.fetch_add (1);
    return statusText;
}

void OmniProcessor::badCat()
{
    if (catHistory.empty())
        return;
    auto u = catHistory.back();
    catHistory.pop_back();
    apvts.replaceState (u.state);
    currentProgram = u.program;
    statusText = u.status;
    catPatch = u.wasCat;
    presetChangeCount.fetch_add (1);
}

int OmniProcessor::getNumPrograms() { return (int) presets::all().size(); }

void OmniProcessor::setCurrentProgram (int index)
{
    if (! juce::isPositiveAndBelow (index, getNumPrograms()))
        return;
    currentProgram = index;
    catPatch = false;
    catHistory.clear();
    presets::apply (apvts, index);
    statusText = presets::all()[(size_t) index].name;
    presetChangeCount.fetch_add (1);
}

const juce::String OmniProcessor::getProgramName (int index)
{
    return juce::isPositiveAndBelow (index, getNumPrograms()) ? juce::String (presets::all()[(size_t) index].name)
                                                              : juce::String();
}

void OmniProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("currentProgram", currentProgram, nullptr);
    state.setProperty ("editorScale", editorScale, nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void OmniProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary (data, sizeInBytes);
    if (xml == nullptr || ! xml->hasTagName (apvts.state.getType()))
        return;
    auto tree = juce::ValueTree::fromXml (*xml);
    apvts.replaceState (tree);
    currentProgram = (int) tree.getProperty ("currentProgram", 0);
    editorScale = juce::jlimit (0.7, 1.5, (double) tree.getProperty ("editorScale", 1.0));
    statusText = getProgramName (currentProgram);
    presetChangeCount.fetch_add (1);
}

juce::AudioProcessorEditor* OmniProcessor::createEditor() { return new OmniEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new OmniProcessor(); }
