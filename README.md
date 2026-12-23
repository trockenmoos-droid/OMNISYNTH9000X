<p align="center">
  <img src="docs/banner.jpg" alt="OMNISYNTH 9000 X" width="100%">
</p>

<h1 align="center">OMNISYNTH 9000 X</h1>
<p align="center"><b>The world's first AI-powered quantum-granular astro-synthesizer.</b><br>
<b>v1.0.0</b> (release: 1 Jan 2027) · 77 presets by trockenmoos · <a href="CHANGELOG.md">changelog</a><br>
<i>Not a Synth. A Lifestyle.</i> 🛸🐈‍⬛</p>

<p align="center">
  <a href="../../actions/workflows/build.yml"><img src="../../actions/workflows/build.yml/badge.svg" alt="build"></a>
  <img src="https://img.shields.io/badge/polyphony-96.000*-7dff3a" alt="polyphony">
  <img src="https://img.shields.io/badge/reality-not%20compatible-ff3df2" alt="reality">
  <img src="https://img.shields.io/badge/gluten-0%25-fff23a" alt="gluten free">
</p>

---

After 11 years of development, 47 existential crises, 3 broken CPUs and one suspicious encounter with a quantum raccoon, it's finally here.

**OMNISYNTH 9000 X** — the world's first AI-powered quantum-granular astro-synthesizer. It doesn't generate sound. It generates alternate realities in which sound has never existed. Featuring 96,000-voice polyphony (depending on the alignment of Jupiter), infinite modulation, black-hole reverb, psychoactive spectral resurrection and a built-in LSD mode.

Hand-coded entirely by a caffeinated monk in a basement somewhere between CERN and Ableton HQ. No presets were harmed during development. Your neighbours, however, may never recover.

**€49.99 until the next Big Bang.**

Not compatible with reality. VST3, AAX, possibly your toaster.

*Because ordinary synthesis is for people who still believe in time.* 🛸🐈‍⬛

---

<p align="center"><img src="docs/screenshot.png" alt="OMNISYNTH 9000 X screenshot" width="100%"></p>

## ⚠️ Disclosure, for the people who still believe in facts

Behind the marketing department there is a real, working, playable synthesizer. Every knob does something, and every joke on the panel is wired to actual DSP. The table below says what.

- **Price:** free. €49.99 is the price *until the next Big Bang*; we have chosen to wait for it. Free software under the GNU AGPLv3 (see [Licence](#licence)).
- **Polyphony:** 96.000 is the theoretical maximum when Jupiter is at opposition. The plugin computes Jupiter's real alignment from today's date and shows it. The actual polyphony is **16 voices**, each with up to 7 unison oscillators. Both numbers are on the display, because we are a transparent company.
- **AAX:** requires the Avid SDK, which we will download in a parallel universe. You get **VST3, AU (macOS), LV2 (Linux) and a Standalone app.**
- **Toaster:** support pending.
- **The caffeinated monk** is Claude (Anthropic), working from concepts by [trockenmoos](https://www.trockenmoos.com). The code is AI-written, openly.

## What the knobs *actually* do

| On the panel | What it really is |
|---|---|
| **QUANTUM RANDOMIZER** | Every new note gets its own random detune (up to ±25 cents per unison oscillator) and start phase. |
| **INFINITY** | …and the detune keeps random-walking while the note plays. |
| **AI MORPH** | Wave shape. In *Analog Morph*: sine → triangle → saw → square (band-limited). |
| **AI MORPH ON** | The "AI" is a slow sine wave that morphs the shape for you. Every voice has its own. |
| **GENERATOR** | Four oscillator models: *Analog Morph*, *Infinite Chaos* (feedback FM), *Quantum Foam* (resonating noise around the pitch), *Gravity Well* (saw plus two sub-octaves). |
| **CHAOS** | Per-voice random walk on pitch and filter cutoff; faster and wider as you turn it up. |
| **GLITCH** | Bit-crusher, sample-rate decimator and a tempo-synced stutter that repeats slices of the last 16th. |
| **SPREAD** | Unison detune and stereo width. |
| **MOJO** | Saturation before the filter. |
| **BPM** | Tempo for the LFOs, the stutter, the Psycho-Panner and the Time Travel Delay. |
| **ANTI-REALITY** | Ring modulation into a sine wavefolder. |
| **DENSITY** | Unison oscillators per note, 1–7. |
| **BRAINWAVE** | LFO A (one cycle per beat) onto the filter cutoff. |
| **FREQUENCY** | Low-pass filter cutoff (state-variable, TPT). |
| **SELF-LOOP** | Filter resonance, up to a sharp, ringing peak near the top. The filter always keeps some damping, so it does not oscillate on its own. |
| **MULTI-LFO 4X** | LFO A (1/beat, sine) and LFO B (1/bar, triangle) feed the matrix; two more are drawn for morale. |
| **MOD MATRIX** | 4 sources (LFO A, LFO B, Chaos, Velocity) × 6 targets (Pitch, Cutoff, Morph, Anti-Reality, Pan, Mojo). Click a cell to connect. |
| **Time Travel Delay** | Reverse delay on dotted eighths, ping-ponging into the past. |
| **Black Hole Reverb** | A very, very big reverb. |
| **Zombie Chorus** | Three-voice chorus. Undead, but friendly. |
| **Interstellar Phaser** | Stereo phaser with feedback. |
| **Quantum Flanger** | Through-zero-ish flanger whose LFO occasionally tunnels to a random phase. |
| **Psycho-Panner** | Tempo-synced auto-pan that changes its mind about the rate every bar. |
| **Reality Shifter** | Frequency shifter (Hilbert transform): left goes up, right goes down. |
| **DIMENSION** | Wet amount of all of the above. |
| **FLT ENV** | Envelope onto the filter cutoff, up to 4 octaves up or down. |
| **WARP** | Glide: each note slides in from the previous one. |
| **SYNC** | Follows the host tempo and, while playing, the host's beat position. Without a host, the BPM knob rules. |
| **BUILT-IN LSD MODE** | **L**ow-frequency **S**tochastic **D**rift: every voice wobbles in pitch on its own clock, the filter and the Reality Shifter drift randomly, the effects get wetter and the user interface cycles through every colour there is. |
| **CAT AI** | A cat walks across the panel and programs a random (but safe) patch. The cat tells you what it was thinking. |
| **BAD CAT! (undo)** | Puts things back the way they were before the cat. Remembers 32 cats. |
| **96.000 POLYPHONY!!! (maybe)** | Jupiter's current alignment × 96,000. See disclosure. |

**Mod wheel** adds vibrato, **pitch bend** is ±2 semitones. There is a soft ceiling on the output, for the neighbours' sake.

## Presets — 77 of them, by trockenmoos

Each button on the top row opens its category; **< >** in the display step through the whole library. Presets are loudness-matched, and loading one leaves your Volume and Host Sync alone: each preset carries its own small level correction, which is added to your Volume and saved with the project.

| Category | Presets |
|---|---|
| **COSMIC** | Andromeda Drift · Nebula Choir · Event Horizon Pad · Solar Wind · Orbit Lullaby · Pulsar Bells · Dark Matter Hum · Kuiper Belt |
| **GRAVITY** | Gravity Well · Neutron Star · Sub Orbit · Acid Comet · Tidal Lock · Heavy Element · Roche Limit · Escape Velocity |
| **AI DREAMS** | Deep Dream · Neural Garden · Latent Space · Hallucination · Prompt Engineer · Token Rain · Training Loss · Overfitted |
| **BASSHOLE** | Basshole · Reese Event · Wobble Singularity · Spaghettification · Low Earth Orbit · Dubstep Of Doom · Wormhole Growl · Mass Extinction |
| **NOISE** | Static Universe · Cosmic Background · Geiger Counter · Radio Telescope · Broken Satellite · Sandstorm On Mars · White Hole · Fax From Saturn |
| **QUANTUM** | Superposition · Schroedinger's Pad · Entangled Pluck · Tunnel Effect · Heisenberg Lead · Planck Rain · Many Worlds · Spooky Action |
| **RAVE** | Hyperdrive Supersaw · Hoover Nebula · Laser Cat Stab · Acid Supernova · Warehouse 9000 · Trance Gate To Mars · Rave Raccoon · Big Room Black Hole |
| **PRISM** | Prism Of Light · Liquid Light Show · Organ In Orbit · Slide Guitar To Venus · Synth Cathedral · Tape Machine Ghost · Lunar Lead · Kaleidoscope |
| **OTHER DIMENSION** | BIG BANG (Init) · Toaster Mode · Neighbour Destroyer · Jupiter Aligned · Raccoon Meditation · Moo More Sound · Built-in LSD Mode · Works With Coffee · Bad Kitty · 47 Existential Crises · 100% Gluten Free · Mind Control (v2 Preview) · Foehn Over Dachstein |

All presets are also exposed to the host as programs. They live in [`Source/Presets.cpp`](Source/Presets.cpp) as one readable line each, so adding your own is easy; the render test checks every line.

## Download

Every push builds the plugin for Windows, macOS (Universal) and Linux via GitHub Actions; open the latest run under **Actions** and download the artefacts. Tagged versions (`v*`) are attached to a **Release**.

| Platform | Formats | Install to |
|---|---|---|
| Windows | VST3, Standalone | `C:\Program Files\Common Files\VST3` |
| macOS | VST3, AU, Standalone | `~/Library/Audio/Plug-Ins/VST3` and `…/Components` |
| Linux | VST3, LV2, Standalone | `~/.vst3`, `~/.lv2` |

The macOS build is made on macOS 26 (Tahoe) with Apple Silicon. It is a Universal binary (Apple Silicon and Intel) with an ad-hoc signature, and the Audio Unit passes Apple's `auval` check. It is **not notarised** (that needs a paid Apple developer account), so macOS blocks it the first time. To unblock it, type `xattr -dr com.apple.quarantine ` (with a space at the end) into Terminal, drag the plugin onto the Terminal window and press Enter.

## Build it yourself

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

JUCE 8.0.15 is fetched automatically. On Linux, install the usual JUCE dependencies first (see the workflow file).

### Tests

The offline render test checks the preset table, plays all 77 presets and 25 Cat AI patches headlessly, tests the Cat undo, and checks that sound comes out, that it stops when the key is released, that nothing clips or produces NaNs, and that it runs faster than real time. It writes a WAV per preset.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DOMNI_BUILD_TESTS=ON
cmake --build build --target OmniRender
./build/OmniRender_artefacts/Release/OmniRender renders        # renders + checks
./build/OmniRender_artefacts/Release/OmniRender --snapshot docs/screenshot.png 1   # GUI screenshot
```

Expected last line: `THE UNIVERSE SURVIVED (0 failures)`.

## Features from the banner, honestly assessed

- ✅ Ultra-Realistic Quantum Analog Modeling — band-limited oscillators with per-voice drift
- ✅ AI-Powered Dream Presets — a whole category of them, plus a cat
- ✅ 1000+ Factory Sounds (or more!) — 77, but Cat AI makes infinitely many
- ✅ Built-in LSD Mode — see above
- ✅ Works with Coffee — there is a preset called that
- ✅ 100% Gluten Free — verified
- ⏳ Supports Mind Control — planned for v2

## Licence

OMNISYNTH 9000 X is free software: you can redistribute it and/or modify it under the terms of the **GNU Affero General Public License, version 3**, as published by the Free Software Foundation. See [LICENSE](LICENSE) for the full text.

The plugin is built with [JUCE](https://juce.com), used here under the AGPLv3 arm of its dual licence, together with the Steinberg VST3 SDK that ships with JUCE. Choosing AGPLv3 is what keeps those licences compatible, and it is why the complete source is published here.

It comes with no warranty.

---

<p align="center"><i>A side quest of <a href="https://www.trockenmoos.com/plugins/">trockenmoos audio plugins</a>.<br>
Because you deserve better. ♥</i></p>
