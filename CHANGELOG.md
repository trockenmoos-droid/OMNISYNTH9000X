# Changelog

All notable changes to OMNISYNTH 9000 X, in a timeline that may or may not be linear.

## v1.0.0 — 1 Jan 2027 · "The Library of Alexandria, but cosmic"

### Presets
- **77 factory presets by trockenmoos**, in nine categories: COSMIC, GRAVITY, AI DREAMS, BASSHOLE, NOISE, QUANTUM, RAVE, PRISM and OTHER DIMENSION (8 each, 13 in the other dimension).
- Each category button opens a menu of its presets; **< >** step through the whole library.
- The preset bar shows name, category, author and position (e.g. `5 / 77`).
- Presets are **loudness-matched**, so switching does not ambush your speakers.
- Loading a preset leaves **Volume** and **Host Sync** alone; those are yours. Each preset's loudness match is a separate level correction added on top, saved with the project.

### New
- **HOST SYNC** (on by default): LFOs, stutter, Psycho-Panner and Time Travel Delay follow the host tempo, and the LFOs lock to the host's beat position while playing. Without a host, the BPM knob is used. The display shows which tempo is active.
- **FLT ENV**: the envelope now moves the filter, up to 4 octaves up or down. Double-click to reset.
- **WARP**: glide. Notes slide in from the previous note.
- **BAD CAT! (undo)**: undoes Cat AI, up to 32 cats back.
- **Resizable window** (70–150 %); the size is remembered with your project.
- **Version badge** in the header.

### Under the hood
- **JUCE 8.0.15**, up from 8.0.4 (same version as the other trockenmoos plugins).
- **macOS build on macOS 26 (Tahoe), Apple Silicon**, like the other trockenmoos plugins: Universal binary (checked), ad-hoc signature, Audio Unit validated with `auval`, bundles packed with `ditto` so they arrive intact.
- New test: opens and closes the plugin window 25 times like a host would, while playing, switching presets and letting the cat in.

### Fixed
- Category buttons and envelope captions fit their space.
- The window size was not restored when reopening the plugin.
- Presets set the Volume knob after all; now they only apply their level correction (see Presets).
- Dimensional FX switched on and off with a click; each now fades over 15 ms.
- A switched-off effect kept its tail and played it again when switched back on, even after minutes of silence; effects are now emptied once faded out.
- Voice stealing (the 17th note) clicked; the stolen voice now fades out over 8 ms, continuing its waveform.
- The audio thread allocated memory on every block (parameters were looked up by name); now none.
- With HOST SYNC, the Glitch stutter and the Psycho-Panner ran on their own clock; they now follow the song position while the host plays.
- A Cat AI patch came back with the previous preset's name after reopening a project; the cat's state is now saved.
- On/off parameters kept odd in-between values set by a host, so pluginval reported them as not restored from the saved state; they now store exactly on or off.

### Licence
- **GNU AGPLv3** (the licence of JUCE's free version), instead of MIT. The licence text is included in every download.

## v0.9.0 — 28 Nov 2026 · "The next Big Bang"
- First release: 16 voices × up to 7 unison oscillators, 4 generator models, chaos, glitch, mod matrix, 7 Dimensional FX, LSD mode, Cat AI, 16 presets.
- Fixed before release: releasing a pad during its attack with low sustain could make it ring for about 90 seconds.
