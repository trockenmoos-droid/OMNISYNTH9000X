// Regression checks for the issues found before the v1.0.0 release (C1-C8).
// Each check prints what it measured and returns true when it passes.
#pragma once
#include "../Source/PluginProcessor.h"
#include "../Source/Presets.h"
#include "../Source/DimensionalFX.h"
#include <atomic>
#include <cstdio>
#include <new>

// ---- allocation counter (C5) ------------------------------------------------
namespace alloccount
{
    inline std::atomic<long> count { 0 };
    inline thread_local bool active = false;
}

void* operator new (std::size_t n)
{
    if (alloccount::active) alloccount::count.fetch_add (1);
    if (auto* p = std::malloc (n == 0 ? 1 : n)) return p;
    throw std::bad_alloc();
}
void* operator new[] (std::size_t n)
{
    if (alloccount::active) alloccount::count.fetch_add (1);
    if (auto* p = std::malloc (n == 0 ? 1 : n)) return p;
    throw std::bad_alloc();
}
void operator delete (void* p) noexcept                 { std::free (p); }
void operator delete[] (void* p) noexcept               { std::free (p); }
void operator delete (void* p, std::size_t) noexcept    { std::free (p); }
void operator delete[] (void* p, std::size_t) noexcept  { std::free (p); }

namespace regression
{
    constexpr double rsr = 48000.0;
    constexpr int rblock = 256;

    /** A host transport for the sync tests. */
    struct FakeHead : juce::AudioPlayHead
    {
        double ppq = 0.0, bpm = 120.0;
        bool playing = true;
        juce::Optional<PositionInfo> getPosition() const override
        {
            PositionInfo p;
            p.setBpm (bpm);
            p.setPpqPosition (ppq);
            p.setIsPlaying (playing);
            p.setTimeSignature (TimeSignature { 4, 4 });
            return p;
        }
        void advance (int samples) { if (playing) ppq += samples / rsr * bpm / 60.0; }
    };

    struct Rig
    {
        OmniProcessor p;
        juce::AudioBuffer<float> buf { 2, rblock };
        std::vector<float> outL, outR;
        FakeHead* head = nullptr;

        Rig() { p.prepareToPlay (rsr, rblock); }

        void set (const juce::String& id, float plain)
        {
            auto* prm = p.apvts.getParameter (id);
            prm->setValueNotifyingHost (prm->convertTo0to1 (plain));
        }
        float get (const juce::String& id) const { return p.apvts.getRawParameterValue (id)->load(); }

        /** Renders `seconds`; events are (sample offset from now, message). */
        void run (double seconds, std::vector<std::pair<int, juce::MidiMessage>> events = {})
        {
            const int total = (int) (seconds * rsr);
            for (int pos = 0; pos < total; pos += rblock)
            {
                juce::MidiBuffer midi;
                for (auto& [at, m] : events)
                    if (at >= pos && at < pos + rblock)
                        midi.addEvent (m, at - pos);
                p.processBlock (buf, midi);
                for (int i = 0; i < rblock; ++i)
                {
                    outL.push_back (buf.getSample (0, i));
                    outR.push_back (buf.getSample (1, i));
                }
                if (head != nullptr) head->advance (rblock);
            }
        }
        size_t now() const { return outL.size(); }
    };

    /** Largest second difference (the size of a kink) in [from, to). */
    inline float maxKink (const std::vector<float>& x, size_t from, size_t to)
    {
        float m = 0.0f;
        for (size_t i = juce::jmax<size_t> (from, 2); i < juce::jmin (to, x.size()); ++i)
            m = juce::jmax (m, std::abs (x[i] - 2.0f * x[i - 1] + x[i - 2]));
        return m;
    }
    inline float peak (const std::vector<float>& x, size_t from, size_t to)
    {
        float m = 0.0f;
        for (size_t i = from; i < juce::jmin (to, x.size()); ++i) m = juce::jmax (m, std::abs (x[i]));
        return m;
    }
    inline float rms (const std::vector<float>& x, size_t from, size_t to)
    {
        double s = 0; size_t n = 0;
        for (size_t i = from; i < juce::jmin (to, x.size()); ++i) { s += (double) x[i] * x[i]; ++n; }
        return (float) std::sqrt (s / (double) juce::jmax<size_t> (1, n));
    }
    inline float db (float v) { return juce::Decibels::gainToDecibels (v, -150.0f); }

    inline int presetIndex (const juce::String& name)
    {
        const auto& l = presets::all();
        for (int i = 0; i < (int) l.size(); ++i) if (l[(size_t) i].name == name) return i;
        return -1;
    }

    /** A quiet, slow sine: kinks from it alone stay far below 0.0001. */
    inline void sinePatch (Rig& r)
    {
        r.p.setCurrentProgram (presetIndex ("100% Gluten Free"));
        r.set (ids::volume, -6.0f);
        r.set (ids::release, 6.0f);
        r.set (ids::sustain, 1.0f);
        r.set (ids::dimension, 1.0f);
        r.set (ids::chaos, 0.0f);       // deterministic: no drift, no LFO on the filter
        r.set (ids::brainwave, 0.0f);
        r.set (ids::quantum, 0.0f);
    }

    // ---- C1 ------------------------------------------------------------------
    inline bool presetsKeepVolume()
    {
        Rig r;
        r.set (ids::volume, -24.0f);
        r.p.setCurrentProgram (presetIndex ("Andromeda Drift"));
        const float after = r.get (ids::volume);

        // The Volume knob still sets the level: a held sine, -6 then -24 dB in
        // one run, must come out 18 dB apart.
        Rig q;
        sinePatch (q);
        q.run (1.0, { { 0, juce::MidiMessage::noteOn (1, 48, (juce::uint8) 100) } });
        const float l6 = db (rms (q.outL, (size_t) (0.5 * rsr), q.now()));
        q.set (ids::volume, -24.0f);
        const size_t from = q.now() + (size_t) (0.2 * rsr);
        q.run (1.0);
        const float l24 = db (rms (q.outL, from, q.now()));
        std::printf ("  C1 Volume after loading a preset: set -24 dB -> %.1f dB; held sine at -6 / -24 dB: %.1f / %.1f dBFS (%.1f dB apart)\n",
                     after, l6, l24, l6 - l24);
        return std::abs (after + 24.0f) < 0.05f && std::abs ((l6 - l24) - 18.0f) < 0.5f;
    }

    // ---- C2 ------------------------------------------------------------------
    inline bool effectsFade()
    {
        bool ok = true;
        std::printf ("  C2 kink when switching (held 65 Hz sine, quiet < 0.0001):\n");
        for (const auto& e : fxlist::entries)
        {
            Rig r;
            sinePatch (r);
            r.run (1.0, { { 0, juce::MidiMessage::noteOn (1, 36, (juce::uint8) 100) } });
            const float base = maxKink (r.outL, r.now() - 4800, r.now());

            const size_t onAt = r.now();
            r.set (e.id, 1.0f);
            r.run (1.0);
            const float on = juce::jmax (maxKink (r.outL, onAt - 4, onAt + 96), maxKink (r.outR, onAt - 4, onAt + 96));

            const size_t offAt = r.now();
            r.set (e.id, 0.0f);
            r.run (0.3);
            const float off = juce::jmax (maxKink (r.outL, offAt - 4, offAt + 96), maxKink (r.outR, offAt - 4, offAt + 96));

            const bool pass = on < 0.002f && off < 0.002f;
            std::printf ("     %-20s base %.5f  on %.5f  off %.5f  %s\n", e.label, base, on, off, pass ? "" : "<-");
            ok = ok && pass;
        }
        return ok;
    }

    // ---- C3 ------------------------------------------------------------------
    inline bool noStaleTails()
    {
        bool ok = true;
        for (const char* id : { ids::fxHole, ids::fxTime })
        {
            Rig r;
            r.p.setCurrentProgram (presetIndex ("Pulsar Bells"));
            r.set (ids::fxHole, 0.0f); r.set (ids::fxTime, 0.0f);
            r.set (id, 1.0f);
            r.set (ids::dimension, 1.0f);
            r.run (1.0, { { 0, juce::MidiMessage::noteOn (1, 64, (juce::uint8) 120) },
                          { (int) (0.5 * rsr), juce::MidiMessage::noteOff (1, 64) } });
            r.set (id, 0.0f);
            r.run (6.0);
            const size_t onAt = r.now();
            r.set (id, 1.0f);
            r.run (1.5);
            const float back = db (peak (r.outL, onAt, r.now()));
            const bool pass = back < -90.0f;
            std::printf ("  C3 %-18s returns after 6 s silence at %.1f dBFS %s\n",
                         id == ids::fxHole ? "Black Hole Reverb" : "Time Travel Delay", back, pass ? "" : "<-");
            ok = ok && pass;
        }
        return ok;
    }

    // ---- C4 ------------------------------------------------------------------
    inline bool stealingIsSmooth()
    {
        Rig r;
        sinePatch (r);
        r.set (ids::density, 1.0f);
        std::vector<std::pair<int, juce::MidiMessage>> ev;
        for (int k = 0; k < OmniProcessor::numVoices; ++k)
            ev.push_back ({ k * 480, juce::MidiMessage::noteOn (1, 30 + k, (juce::uint8) 100) });
        for (int k = 0; k < OmniProcessor::numVoices; ++k)
            ev.push_back ({ (int) rsr + k * 10, juce::MidiMessage::noteOff (1, 30 + k) });
        r.run (1.5, ev);                                  // 16 voices ringing out
        const float base = maxKink (r.outL, r.now() - 2400, r.now());
        const size_t at = r.now();
        r.run (0.2, { { 0, juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100) } });   // 17th note steals
        const float k = juce::jmax (maxKink (r.outL, at, at + 48), maxKink (r.outR, at, at + 48));

        // Reference: the same note started on a free voice (its own attack).
        Rig f;
        sinePatch (f);
        f.set (ids::density, 1.0f);
        f.run (0.1);
        const size_t fat = f.now();
        f.run (0.2, { { 0, juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100) } });
        const float free = juce::jmax (maxKink (f.outL, fat, fat + 48), maxKink (f.outR, fat, fat + 48));
        std::printf ("  C4 kink when the 17th note steals a ringing voice: %.5f (same note on a free voice: %.5f, ringing voices alone: %.5f)\n",
                     k, free, base);
        return k < 0.002f;
    }

    // ---- C5 ------------------------------------------------------------------
    inline bool noAllocationsInProcessBlock()
    {
        Rig r;
        r.p.setCurrentProgram (presetIndex ("Kaleidoscope"));
        FakeHead head;
        r.p.setPlayHead (&head);
        r.head = &head;
        r.run (0.5, { { 0, juce::MidiMessage::noteOn (1, 60, (juce::uint8) 100) } });   // warm up

        long worst = 0, total = 0;
        juce::MidiBuffer midi;
        midi.ensureSize (256);
        for (int b = 0; b < 200; ++b)
        {
            midi.clear();
            if (b % 20 == 0)  midi.addEvent (juce::MidiMessage::noteOn  (1, 48 + b / 20, (juce::uint8) 90), 3);
            if (b % 20 == 10) midi.addEvent (juce::MidiMessage::noteOff (1, 48 + b / 20), 5);
            alloccount::count = 0;
            alloccount::active = true;
            r.p.processBlock (r.buf, midi);
            alloccount::active = false;
            head.advance (rblock);
            worst = juce::jmax (worst, (long) alloccount::count);
            total += alloccount::count;
        }
        std::printf ("  C5 allocations per processBlock: worst %ld, average %.1f\n", worst, total / 200.0);
        r.p.setPlayHead (nullptr);
        return worst == 0;
    }

    // ---- C6 ------------------------------------------------------------------
    inline std::vector<float> renderSynced (double startPpq, bool psycho)
    {
        Rig r;
        FakeHead head;
        head.ppq = startPpq;
        r.p.setPlayHead (&head);
        r.head = &head;
        sinePatch (r);
        r.set (ids::sync, 1.0f);
        if (psycho) r.set (ids::fxPsycho, 1.0f);
        else        r.set (ids::glitch, 0.9f);
        r.run (2.0, { { 0, juce::MidiMessage::noteOn (1, 48, (juce::uint8) 100) } });
        r.p.setPlayHead (nullptr);
        auto out = r.outL;
        out.insert (out.end(), r.outR.begin(), r.outR.end());
        return out;
    }

    /** Glitch stutter straight on the effect: a slow ramp goes in, and every
        stutter shows up as the output leaving the ramp. Returns, in samples,
        how far the stutter starts are from the song's sixteenth grid. */
    inline double stutterGridError (double startPpq, int& starts)
    {
        DimensionalFX fx;
        fx.prepare (rsr, rblock);
        FxSettings s;
        s.glitch = 0.55f;
        s.bpm = 120.0f;
       #ifdef OMNI_FX_HAS_HOST_POSITION
        s.hostPlaying = true;
       #endif
        const double sixteenth = rsr * 60.0 / 120.0 / 4.0;
        juce::AudioBuffer<float> b (2, rblock);
        double worst = 0.0;
        starts = 0;
        bool inStutter = false;
        int t = 0;
        for (int blk = 0; blk < (int) (8.0 * rsr) / rblock; ++blk)
        {
           #ifdef OMNI_FX_HAS_HOST_POSITION
            s.hostPpq = startPpq + t / rsr * 2.0;
           #endif
            std::vector<float> in ((size_t) rblock);
            for (int i = 0; i < rblock; ++i)
            {
                in[(size_t) i] = 0.1f + 0.8f * (float) ((t + i) / (8.0 * rsr));   // no wrap within the 8 s
                b.setSample (0, i, in[(size_t) i]);
                b.setSample (1, i, in[(size_t) i]);
            }
            fx.process (b, s);
            for (int i = 0; i < rblock; ++i, ++t)
            {
                const bool off = std::abs (b.getSample (0, i) - in[(size_t) i]) > 0.05f;
                if (off && ! inStutter)
                {
                    ++starts;
                    const double ppqPos = startPpq + t / rsr * 2.0;              // 120 BPM: 2 beats per second
                    // Stutter slices repeat every 1/2, 1/4 or 1/8 of a sixteenth, so
                    // every start must sit on the 1/32-beat grid of the song.
                    double phase = std::fmod (ppqPos * 32.0, 1.0);
                    phase = juce::jmin (phase, 1.0 - phase);
                    worst = juce::jmax (worst, phase * sixteenth / 8.0);
                }
                inStutter = off;
            }
        }
        return worst;
    }

    inline bool followsSongPosition()
    {
        int n0 = 0, n1 = 0;
        const double e0 = stutterGridError (0.0, n0), e1 = stutterGridError (0.1, n1);

        // Psycho-Panner: at beat 0.25 the pan LFO must be hard right, at 0.75 hard left.
        auto balance = [] (double ppq)
        {
            auto v = renderSynced (ppq, true);
            const size_t n = v.size() / 2;
            std::vector<float> L (v.begin(), v.begin() + (long) n), R (v.begin() + (long) n, v.end());
            const size_t a = (size_t) (0.05 * rsr), b = (size_t) (0.06 * rsr);   // just after the attack
            return db (rms (L, a, b)) - db (rms (R, a, b));
        };
        const float b25 = balance (0.25), b75 = balance (0.75);
        std::printf ("  C6 stutter starts off the song's grid by up to %.0f / %.0f samples (start at beat 0 / 0.1; %d / %d stutters)\n"
                     "     Psycho-Panner L-R just after start at beat 0.25 / 0.75: %+.1f / %+.1f dB (expected clearly right / left)\n",
                     e0, e1, n0, n1, b25, b75);
        // 33 samples tolerance: stutter slices fade out over 32 samples before each restart
        return n0 > 3 && n1 > 3 && e0 <= 33.0 && e1 <= 33.0 && b25 < -6.0f && b75 > 6.0f;
    }

    // ---- C7 ------------------------------------------------------------------
    inline bool catSurvivesSaving()
    {
        OmniProcessor a;
        a.setCurrentProgram (presetIndex ("Event Horizon Pad"));
        a.runCatAI();
        const auto said = a.statusText;
        juce::MemoryBlock mb;
        a.getStateInformation (mb);
        OmniProcessor b;
        b.setStateInformation (mb.getData(), (int) mb.getSize());
        std::printf ("  C7 after reload: \"%s\" (cat %s), expected \"%s\"\n",
                     b.statusText.toRawUTF8(), b.catPatch ? "yes" : "no", said.toRawUTF8());
        return b.catPatch && b.statusText == said;
    }

    // ---- C8 ------------------------------------------------------------------
    inline bool boolsRestore()
    {
        // pluginval's check: odd raw values, save, change, restore, compare.
        OmniProcessor a;
        juce::Random rnd (10);
        auto params = a.getParameters();
        for (auto* prm : params) prm->setValueNotifyingHost (rnd.nextFloat());
        std::vector<float> saved;
        for (auto* prm : params) saved.push_back (prm->getValue());
        juce::MemoryBlock mb;
        a.getStateInformation (mb);
        for (auto* prm : params) prm->setValueNotifyingHost (rnd.nextFloat());
        a.setStateInformation (mb.getData(), (int) mb.getSize());

        int bad = 0, bools = 0;
        for (size_t i = 0; i < params.size(); ++i)
        {
            const bool isBool = params[i]->isBoolean();
            bools += isBool ? 1 : 0;
            if (std::abs (params[i]->getValue() - saved[i]) > 0.01f) ++bad;
        }
        std::printf ("  C8 parameters not restored by setStateInformation: %d (of %d, %d switches)\n",
                     bad, (int) params.size(), bools);
        return bad == 0;
    }

    inline int runAll()
    {
        int failures = 0;
        auto t = [&] (bool ok, const char* name) { if (! ok) { ++failures; std::printf ("   FAIL: %s\n", name); } };
        t (presetsKeepVolume(),           "C1 presets keep the user's volume");
        t (effectsFade(),                 "C2 effects fade in and out");
        t (noStaleTails(),                "C3 no stale tails after switching back on");
        t (stealingIsSmooth(),            "C4 voice stealing without a click");
        t (noAllocationsInProcessBlock(), "C5 no allocations in processBlock");
        t (followsSongPosition(),         "C6 stutter and Psycho-Panner follow the song position");
        t (catSurvivesSaving(),           "C7 Cat AI state is saved");
        t (boolsRestore(),                "C8 every parameter restored from state");
        return failures;
    }
}
