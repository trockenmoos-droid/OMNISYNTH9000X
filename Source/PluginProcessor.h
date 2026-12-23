#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Voice.h"
#include "DimensionalFX.h"

class OmniProcessor : public juce::AudioProcessor
{
public:
    OmniProcessor();
    ~OmniProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "OMNISYNTH 9000 X"; }
    bool acceptsMidi()  const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    /** Message thread only. Lets a cat program the synth. */
    juce::String runCatAI();

    /** BAD CAT! Undoes the most recent CAT AI patch. */
    void badCat();
    bool canUndoCat() const { return ! catHistory.empty(); }

    /** Current editor zoom, remembered with the session. */
    double editorScale = 1.0;

    /** 0..1, how well Jupiter currently lines up with Earth and Sun. */
    static double jupiterAlignment (juce::Time when = juce::Time::getCurrentTime());

    static constexpr int numVoices = 16;   // the honest number
    static constexpr int scopeSize = 4096;

    juce::AudioProcessorValueTreeState apvts;

    // --- read by the editor ----------------------------------------------------
    std::array<float, scopeSize> scope {};
    std::atomic<int>    scopeWrite { 0 };
    std::atomic<int>    activeVoices { 0 };
    std::atomic<double> lfoPhaseAView { 0.0 }, lfoPhaseBView { 0.0 };
    std::atomic<int>    presetChangeCount { 0 };
    std::atomic<float>  effectiveBpm { 128.0f };
    std::atomic<bool>   followingHost { false };
    juce::String        statusText { "BIG BANG (Init)" };   // message thread only
    bool                catPatch = false;                    // true after CAT AI, until a preset loads

    /** Level correction of the loaded preset in dB (its loudness match), added
        to the user's Volume. Presets never move the Volume knob itself. */
    std::atomic<float>  presetTrimDb { 0.0f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    void gatherShared();
    /** Raw parameter values, looked up once in the constructor so the audio
        thread never searches by name (which allocated a juce::String each time). */
    struct ParamRefs
    {
        std::atomic<float> *generator = nullptr, *morph = nullptr, *morphAuto = nullptr, *quantum = nullptr, *infinity = nullptr, *chaos = nullptr, *glitch = nullptr, *spread = nullptr;
        std::atomic<float> *mojo = nullptr, *bpm = nullptr, *antiReality = nullptr, *density = nullptr, *brainwave = nullptr, *frequency = nullptr, *selfLoop = nullptr, *attack = nullptr;
        std::atomic<float> *decay = nullptr, *sustain = nullptr, *release = nullptr, *filterEnv = nullptr, *glide = nullptr, *fxTime = nullptr, *fxHole = nullptr, *fxZombie = nullptr;
        std::atomic<float> *fxStellar = nullptr, *fxFlanger = nullptr, *fxPsycho = nullptr, *fxReality = nullptr, *dimension = nullptr, *lsd = nullptr, *volume = nullptr, *sync = nullptr;
    };
    ParamRefs prm;
    static float v (const std::atomic<float>* a) noexcept { return a->load (std::memory_order_relaxed); }
    std::array<std::array<std::atomic<float>*, matrix::numTargets>, matrix::numSources> mxValues {};

    juce::Synthesiser synth;
    SharedState shared;
    DimensionalFX fx;
    FxSettings fxSettings;

    double sr = 48000.0;
    double lfoPhaseA = 0.0, lfoPhaseB = 0.0;
    float  modWheel = 0.0f;

    // LSD drift
    juce::Random lsdRng { 1966 };
    float lsdCut = 0.0f, lsdCutTarget = 0.0f, lsdShift = 0.0f, lsdShiftTarget = 0.0f;
    int   lsdCounter = 0;

    juce::LinearSmoothedValue<float> gain;
    float dcXL = 0, dcYL = 0, dcXR = 0, dcYR = 0;

    juce::Random catRng;
    struct CatUndo { juce::ValueTree state; int program; juce::String status; bool wasCat; float trimDb; };
    std::vector<CatUndo> catHistory;
    double lastNoteHz = 0.0;
    double hostPpq = 0.0;
    bool   hostPlaying = false;
    int currentProgram = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (OmniProcessor)
};
