// Offline render test. Plays every preset and a batch of CAT AI patches
// headlessly, checks that sound comes out, that it stops when it should,
// that nothing explodes, and that it runs faster than real time.
// Build with -DOMNI_BUILD_TESTS=ON, run: OmniRender <outdir>

#include "../Source/PluginProcessor.h"
#include "../Source/Presets.h"
#include <juce_audio_formats/juce_audio_formats.h>
#include <cstdio>

namespace
{
    constexpr double sr = 48000.0;
    constexpr int block = 512;

    struct Result { float peak = 0, rmsHeld = 0, rmsTail = 0; bool finite = true; double rtFactor = 0; };

    Result render (OmniProcessor& p, juce::AudioBuffer<float>& out, double holdSec, double tailSec)
    {
        const int holdLen = (int) (sr * holdSec), total = holdLen + (int) (sr * tailSec);
        out.setSize (2, total);
        out.clear();

        Result r;
        double sumHeld = 0, sumTail = 0;
        int nHeld = 0, nTail = 0;
        const auto t0 = juce::Time::getMillisecondCounterHiRes();

        juce::AudioBuffer<float> buf (2, block);
        for (int pos = 0; pos < total; pos += block)
        {
            const int n = juce::jmin (block, total - pos);
            buf.setSize (2, n, false, false, true);
            juce::MidiBuffer midi;
            if (pos == 0)
                for (int note : { 48, 55, 60, 64, 67 })
                    midi.addEvent (juce::MidiMessage::noteOn (1, note, (juce::uint8) 100), 0);
            if (pos <= holdLen && holdLen < pos + n)
                for (int note : { 48, 55, 60, 64, 67 })
                    midi.addEvent (juce::MidiMessage::noteOff (1, note), holdLen - pos);

            p.processBlock (buf, midi);

            for (int c = 0; c < 2; ++c)
                out.copyFrom (c, pos, buf, c, 0, n);

            for (int i = 0; i < n; ++i)
                for (int c = 0; c < 2; ++c)
                {
                    const float v = buf.getSample (c, i);
                    if (! std::isfinite (v)) r.finite = false;
                    r.peak = juce::jmax (r.peak, std::abs (v));
                    const int idx = pos + i;
                    if (idx > (int) (sr * 0.5) && idx < holdLen) { sumHeld += v * v; ++nHeld; }
                    if (idx > total - (int) (sr * 0.5))          { sumTail += v * v; ++nTail; }
                }
        }

        const double elapsed = (juce::Time::getMillisecondCounterHiRes() - t0) / 1000.0;
        r.rmsHeld = (float) std::sqrt (sumHeld / juce::jmax (1, nHeld));
        r.rmsTail = (float) std::sqrt (sumTail / juce::jmax (1, nTail));
        r.rtFactor = (holdSec + tailSec) / juce::jmax (1e-6, elapsed);
        return r;
    }

    void writeWav (const juce::File& f, const juce::AudioBuffer<float>& b)
    {
        f.deleteFile();
        juce::WavAudioFormat fmt;
        std::unique_ptr<juce::FileOutputStream> os (f.createOutputStream());
        if (os == nullptr) return;
        std::unique_ptr<juce::AudioFormatWriter> w (fmt.createWriterFor (os.get(), sr, 2, 24, {}, 0));
        if (w != nullptr) { os.release(); w->writeFromAudioSampleBuffer (b, 0, b.getNumSamples()); }
    }
}

#include "../Source/PluginEditor.h"

static int snapshot (const juce::File& png, int program, bool cat)
{
    OmniProcessor p;
    p.prepareToPlay (sr, block);
    p.setCurrentProgram (program);
    if (cat) p.runCatAI();

    std::unique_ptr<juce::AudioProcessorEditor> ed (p.createEditor());
    auto* editor = dynamic_cast<OmniEditor*> (ed.get());

    juce::AudioBuffer<float> buf (2, block);
    for (int frame = 0; frame < 70; ++frame)
    {
        for (int k = 0; k < 3; ++k)
        {
            juce::MidiBuffer midi;
            if (frame == 0 && k == 0)
                for (int note : { 45, 57, 60, 64, 71 })
                    midi.addEvent (juce::MidiMessage::noteOn (1, note, (juce::uint8) 110), 0);
            p.processBlock (buf, midi);
        }
        editor->advanceFrame();
    }

    auto img = editor->createComponentSnapshot (editor->getLocalBounds(), true, 1.0f);
    png.deleteFile();
    juce::FileOutputStream os (png);
    juce::PNGImageFormat fmt;
    return fmt.writeImageToStream (img, os) ? 0 : 1;
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;

    if (argc > 3 && juce::String (argv[1]) == "--snapshot")
        return snapshot (juce::File::getCurrentWorkingDirectory().getChildFile (argv[2]),
                         juce::String (argv[3]).getIntValue(), argc > 4);
    const juce::File outDir (argc > 1 ? juce::File::getCurrentWorkingDirectory().getChildFile (argv[1])
                                      : juce::File::getCurrentWorkingDirectory().getChildFile ("renders"));
    outDir.createDirectory();

    int failures = 0;
    auto check = [&] (bool ok, const juce::String& what)
    {
        if (! ok) { ++failures; std::printf ("   FAIL: %s\n", what.toRawUTF8()); }
    };

    std::printf ("Jupiter alignment today: %.0f%%\n\n", OmniProcessor::jupiterAlignment() * 100.0);
    for (const auto& e : presets::parseErrors())
        check (false, "preset table: " + e);
    std::printf ("%d presets by trockenmoos\n\n", (int) presets::all().size());
    std::printf ("%-16s %-26s %7s %8s %9s %7s\n", "category", "preset", "peak", "rms(on)", "rms(end)", "x rt");

    const auto& list = presets::all();
    for (int i = 0; i < (int) list.size(); ++i)
    {
        OmniProcessor p;
        p.prepareToPlay (sr, block);
        p.setCurrentProgram (i);

        juce::AudioBuffer<float> out;
        const auto r = render (p, out, 2.5, 9.0);
        const auto& name = list[(size_t) i].name;
        std::printf ("%-16s %-26s %7.3f %8.4f %9.5f %7.1f\n", list[(size_t) i].category.toRawUTF8(), name.toRawUTF8(),
                     r.peak, r.rmsHeld, r.rmsTail, r.rtFactor);

        check (r.finite, name + ": non-finite output");
        check (r.peak < 1.0f, name + ": clipping");
        check (r.peak > 0.05f, name + ": silent");
        check (r.rmsTail < 0.01f, name + ": does not decay");
        check (r.rtFactor > 4.0, name + ": too slow");

        writeWav (outDir.getChildFile (juce::String (i + 1).paddedLeft ('0', 2) + " "
                                       + juce::File::createLegalFileName (name) + ".wav"), out);
    }

    const int numCats = argc > 2 ? juce::String (argv[2]).getIntValue() : 25;
    std::printf ("\nCAT AI stress test (%d deterministic cats):\n", numCats);
    for (int k = 0; k < numCats; ++k)
    {
        OmniProcessor p;
        p.prepareToPlay (sr, block);
        juce::Random catRng (k);
        const auto thought = presets::catAI (p.apvts, catRng);
        juce::AudioBuffer<float> out;
        const auto r = render (p, out, 1.5, 9.0);
        std::printf ("  %-48s peak %.3f rms %.4f end %.5f\n", thought.toRawUTF8(), r.peak, r.rmsHeld, r.rmsTail);
        check (r.finite, "cat " + juce::String (k) + ": non-finite");
        check (r.peak < 1.0f, "cat " + juce::String (k) + ": clipping");
        check (r.rmsTail < 0.02f, "cat " + juce::String (k) + ": does not decay");
        if (r.rmsTail >= 0.02f || ! r.finite || r.peak >= 1.0f)
        {
            juce::String dump;
            for (auto* prm : p.getParameters())
                if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm))
                    if (std::abs (rp->getValue() - rp->getDefaultValue()) > 1e-4f)
                        dump << rp->getParameterID() << "=" << rp->getCurrentValueAsText() << " ";
            std::printf ("     %s\n", dump.toRawUTF8());
        }
        if (k < 3) writeWav (outDir.getChildFile ("cat-ai-" + juce::String (k + 1) + ".wav"), out);
    }

    // State round trip
    {
        OmniProcessor a, b;
        a.setCurrentProgram (3);
        juce::MemoryBlock mb;
        a.getStateInformation (mb);
        b.setStateInformation (mb.getData(), (int) mb.getSize());
        check (b.getCurrentProgram() == 3, "state: program index not restored");
        check (std::abs (a.apvts.getRawParameterValue (ids::morph)->load()
                         - b.apvts.getRawParameterValue (ids::morph)->load()) < 1e-6f, "state: values differ");
    }

    // BAD CAT undo
    {
        OmniProcessor a;
        a.setCurrentProgram (7);
        const float before = a.apvts.getRawParameterValue (ids::frequency)->load();
        a.runCatAI();
        a.runCatAI();
        a.badCat();
        a.badCat();
        check (a.getCurrentProgram() == 7 && ! a.catPatch, "bad cat: program not restored");
        check (std::abs (a.apvts.getRawParameterValue (ids::frequency)->load() - before) < 1e-3f, "bad cat: values not restored");
        check (! a.canUndoCat(), "bad cat: history not empty");
    }

    std::printf ("\n%s (%d failure%s)\n", failures == 0 ? "THE UNIVERSE SURVIVED" : "REALITY BROKE",
                 failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
