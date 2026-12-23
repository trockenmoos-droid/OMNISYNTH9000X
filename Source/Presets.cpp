#include "Presets.h"
#include "Params.h"

/*  The OMNISYNTH 9000 X factory library, by trockenmoos.

    Each preset is a category, a name and a short spec of key=value pairs.
    Anything not mentioned stays at its default. Keys:

      gen    generator 0-3 (Analog Morph, Infinite Chaos, Quantum Foam, Gravity Well)
      morph  auto   q (quantum)   inf (infinity)
      chaos  glitch  spread  mojo  bpm  anti (anti-reality)  dens (density)
      brain (brainwave)  cut (Hz)  res (self-loop)
      a d s r  (envelope, seconds / level)   fenv (-1..1)   glide
      time hole zombie stellar flanger psycho reality   (Dimensional FX on/off)
      dim (dimension)  lsd  vol (dB)
      mxST   mod matrix cell, source S (0 LFO A, 1 LFO B, 2 Chaos, 3 Velo),
             target T (0 pitch, 1 cutoff, 2 morph, 3 anti, 4 pan, 5 mojo)

    No presets were harmed during development.                              */

namespace presets
{
namespace
{
    struct Spec { const char* category; const char* name; const char* spec; };

    const Spec table[] {
        { "OTHER DIMENSION", "BIG BANG (Init)", "" },

        // ---- COSMIC: pads and slow light ---------------------------------
        { "COSMIC", "Andromeda Drift",   "morph=.55 auto=1 q=.4 dens=5 spread=.6 chaos=.15 brain=.2 cut=3500 res=.3 a=1.2 d=1.5 s=.8 r=3 bpm=90 hole=1 zombie=1 stellar=1 dim=.6 mx11=1 mx04=1 vol=-4" },
        { "COSMIC", "Nebula Choir",      "morph=.25 auto=1 q=.3 dens=7 spread=.7 cut=2400 res=.2 a=2 d=2 s=.85 r=4 hole=1 zombie=1 dim=.65 mx12=1 vol=-6.5" },
        { "COSMIC", "Event Horizon Pad", "gen=1 morph=.2 auto=1 dens=4 spread=.5 cut=1800 res=.35 fenv=.3 a=1.5 d=2 s=.7 r=5 hole=1 reality=1 dim=.7 vol=-9" },
        { "COSMIC", "Solar Wind",        "gen=2 morph=.6 dens=4 spread=.6 chaos=.2 cut=5000 res=.3 a=1 d=1 s=.8 r=3 hole=1 flanger=1 dim=.55 mx01=1 vol=-12" },
        { "COSMIC", "Orbit Lullaby",     "morph=.1 dens=3 spread=.3 q=.25 cut=2200 a=.6 d=1.5 s=.7 r=3.5 bpm=70 time=1 hole=1 dim=.55 mx00=1 vol=-11" },
        { "COSMIC", "Pulsar Bells",      "gen=1 morph=.45 dens=2 spread=.25 cut=7000 res=.15 a=.002 d=1.2 s=.15 r=2.5 bpm=100 time=1 hole=1 dim=.55 vol=-6" },
        { "COSMIC", "Dark Matter Hum",   "gen=3 morph=.4 dens=3 spread=.35 cut=700 res=.45 brain=.2 a=1.5 d=2 s=.9 r=4 bpm=60 hole=1 stellar=1 dim=.6 vol=-10" },
        { "COSMIC", "Kuiper Belt",       "gen=2 morph=.35 q=.6 inf=1 dens=6 spread=.8 cut=4200 a=2 d=2 s=.75 r=5 hole=1 zombie=1 reality=1 dim=.7 vol=-6" },

        // ---- GRAVITY: bass --------------------------------------------------
        { "GRAVITY", "Gravity Well",     "gen=3 morph=.7 dens=1 spread=0 cut=900 res=.35 mojo=.45 fenv=.25 a=.003 d=.35 s=.6 r=.2 q=.05 dim=.3 mx31=1 vol=-2.5" },
        { "GRAVITY", "Neutron Star",     "gen=3 morph=1 dens=1 cut=450 res=.5 mojo=.6 fenv=.5 a=.001 d=.25 s=.4 r=.15 q=0 vol=0" },
        { "GRAVITY", "Sub Orbit",        "morph=.15 dens=1 cut=600 res=.1 mojo=.3 a=.003 d=.4 s=.9 r=.2 q=0 glide=.15 vol=-6.5" },
        { "GRAVITY", "Acid Comet",       "morph=.66 dens=1 cut=500 res=.75 mojo=.5 fenv=.6 a=.001 d=.22 s=.15 r=.12 glide=.12 q=0 bpm=135 time=1 dim=.25 vol=-4.5" },
        { "GRAVITY", "Tidal Lock",       "gen=3 morph=.55 dens=2 spread=.12 cut=800 res=.4 brain=.4 bpm=128 a=.002 d=.3 s=.8 r=.2 mojo=.35 vol=-6.5" },
        { "GRAVITY", "Heavy Element",    "gen=1 morph=.5 dens=1 cut=1200 res=.3 mojo=.5 fenv=.35 a=.001 d=.3 s=.5 r=.15 q=0 vol=-2.5" },
        { "GRAVITY", "Roche Limit",      "morph=.95 dens=3 spread=.2 cut=700 res=.55 anti=.15 mojo=.4 fenv=.4 a=.002 d=.3 s=.55 r=.2 vol=-3.5" },
        { "GRAVITY", "Escape Velocity",  "gen=3 morph=.85 dens=1 cut=300 res=.3 fenv=.8 a=.001 d=.5 s=.3 r=.3 glide=.25 mojo=.7 vol=-3.5" },

        // ---- AI DREAMS: evolving, thinking machines -------------------------
        { "AI DREAMS", "Deep Dream",       "gen=1 morph=.35 auto=1 q=.5 inf=1 dens=4 spread=.5 chaos=.25 cut=5000 a=.4 d=1 s=.7 r=2.5 time=1 hole=1 reality=1 dim=.55 mx12=1 mx22=1 vol=-9.5" },
        { "AI DREAMS", "Neural Garden",    "gen=1 morph=.25 auto=1 q=.4 dens=3 spread=.4 chaos=.2 cut=4000 res=.25 a=.8 d=1.5 s=.6 r=3 bpm=84 time=1 hole=1 dim=.55 mx12=1 mx02=1 vol=-11.5" },
        { "AI DREAMS", "Latent Space",     "morph=.4 auto=1 dens=5 spread=.55 chaos=.3 cut=2600 res=.35 brain=.15 a=1.5 d=2 s=.8 r=4 reality=1 hole=1 dim=.6 mx22=1 mx21=1 vol=-8" },
        { "AI DREAMS", "Hallucination",    "gen=1 morph=.7 inf=1 q=.6 chaos=.45 dens=3 spread=.45 cut=3500 a=.3 d=1 s=.6 r=2 lsd=1 stellar=1 time=1 dim=.55 vol=-2" },
        { "AI DREAMS", "Prompt Engineer",  "gen=1 morph=.55 dens=2 cut=5000 res=.2 a=.002 d=.5 s=.3 r=1.2 bpm=118 time=1 psycho=1 dim=.45 mx32=1 vol=0" },
        { "AI DREAMS", "Token Rain",       "gen=2 morph=.5 q=.5 inf=1 dens=4 spread=.6 cut=6500 glitch=.2 a=.005 d=.4 s=.2 r=1.5 bpm=124 time=1 hole=1 dim=.5 vol=-3.5" },
        { "AI DREAMS", "Training Loss",    "morph=.75 auto=1 dens=4 spread=.4 chaos=.25 cut=1500 res=.55 fenv=-.3 a=1 d=2 s=.7 r=3 flanger=1 hole=1 dim=.55 vol=-10.5" },
        { "AI DREAMS", "Overfitted",       "gen=1 morph=.9 dens=6 spread=.35 mojo=.5 anti=.25 cut=3000 res=.4 brain=.3 bpm=128 a=.02 d=.6 s=.7 r=1 zombie=1 dim=.4 vol=-3" },

        // ---- BASSHOLE: the heavy end ----------------------------------------
        { "BASSHOLE", "Basshole",            "gen=3 morph=.9 dens=2 spread=.15 mojo=.75 anti=.2 cut=400 res=.6 brain=.45 bpm=140 a=.002 d=.25 s=.85 r=.15 flanger=1 dim=.35 mx35=1 vol=-4" },
        { "BASSHOLE", "Reese Event",         "morph=.67 dens=4 spread=.3 q=.2 inf=1 mojo=.5 cut=900 res=.3 a=.003 d=.4 s=.9 r=.2 flanger=1 dim=.3 vol=-5.5" },
        { "BASSHOLE", "Wobble Singularity",  "gen=3 morph=.8 dens=2 spread=.1 mojo=.6 cut=350 res=.65 brain=.7 bpm=140 a=.002 d=.3 s=.9 r=.15 vol=-8" },
        { "BASSHOLE", "Spaghettification",   "morph=.9 dens=3 spread=.25 anti=.35 mojo=.7 cut=600 res=.5 brain=.5 bpm=150 glitch=.15 a=.002 d=.3 s=.85 r=.15 flanger=1 dim=.3 vol=-5.5" },
        { "BASSHOLE", "Low Earth Orbit",     "gen=3 morph=.6 dens=1 cut=180 res=.2 mojo=.25 a=.005 d=.5 s=1 r=.25 glide=.1 vol=-7" },
        { "BASSHOLE", "Dubstep Of Doom",     "gen=1 morph=.8 dens=3 spread=.2 mojo=.8 anti=.3 cut=500 res=.6 brain=.65 bpm=140 a=.002 d=.3 s=.9 r=.12 mx01=1 vol=-5.5" },
        { "BASSHOLE", "Wormhole Growl",      "gen=1 morph=.6 dens=2 spread=.15 chaos=.4 mojo=.6 cut=800 res=.5 a=.003 d=.3 s=.85 r=.15 mx21=1 mx23=1 vol=-6.5" },
        { "BASSHOLE", "Mass Extinction",     "gen=3 morph=1 dens=5 spread=.4 mojo=.9 anti=.4 cut=900 res=.6 brain=.4 bpm=170 a=.001 d=.4 s=.9 r=.2 hole=1 dim=.25 vol=-8" },

        // ---- NOISE: texture, static, debris ---------------------------------
        { "NOISE", "Static Universe",     "gen=2 morph=.85 dens=3 spread=.7 chaos=.6 glitch=.45 cut=9000 res=.25 a=.01 d=.3 s=.5 r=1 psycho=1 time=1 dim=.5 vol=-3.5" },
        { "NOISE", "Cosmic Background",   "gen=2 morph=1 dens=5 spread=.8 cut=12000 res=.1 a=1.5 d=2 s=.8 r=4 hole=1 reality=1 dim=.6 vol=-12" },
        { "NOISE", "Geiger Counter",      "gen=2 morph=.9 dens=1 glitch=.6 cut=8000 a=.001 d=.08 s=0 r=.1 bpm=160 psycho=1 dim=.4 vol=-3" },
        { "NOISE", "Radio Telescope",     "gen=2 morph=.7 q=.6 inf=1 chaos=.5 dens=3 spread=.5 cut=3000 res=.5 brain=.3 a=.5 d=1 s=.7 r=2 reality=1 stellar=1 dim=.55 vol=-3" },
        { "NOISE", "Broken Satellite",    "gen=1 morph=.95 chaos=.7 glitch=.55 dens=2 cut=5000 res=.3 a=.005 d=.4 s=.4 r=.6 bpm=133 time=1 psycho=1 dim=.5 vol=0" },
        { "NOISE", "Sandstorm On Mars",   "gen=2 morph=.85 chaos=.4 dens=4 spread=.7 cut=2500 res=.35 brain=.4 bpm=96 a=.8 d=1 s=.8 r=2 flanger=1 psycho=1 dim=.55 vol=-6.5" },
        { "NOISE", "White Hole",          "gen=2 morph=1 dens=7 spread=1 cut=16000 fenv=-.5 a=.001 d=1.5 s=0 r=2 hole=1 dim=.7 vol=-8.5" },
        { "NOISE", "Fax From Saturn",     "gen=1 morph=1 anti=.6 glitch=.4 dens=1 cut=7000 res=.4 a=.001 d=.25 s=.3 r=.2 bpm=145 mx00=1 mx03=1 vol=0" },

        // ---- QUANTUM: uncertain, shimmering ---------------------------------
        { "QUANTUM", "Superposition",     "gen=2 morph=.3 q=.9 inf=1 dens=7 spread=.4 chaos=.35 cut=7000 a=.05 d=.8 s=.6 r=1.8 flanger=1 hole=1 dim=.5 mx20=1 vol=-8.5" },
        { "QUANTUM", "Schroedinger's Pad","morph=.45 q=.8 inf=1 dens=6 spread=.5 cut=3000 a=1 d=1.5 s=.8 r=3 hole=1 zombie=1 dim=.6 vol=-6.5" },
        { "QUANTUM", "Entangled Pluck",   "morph=.6 q=.7 dens=2 spread=.6 cut=2500 res=.4 fenv=.5 a=.001 d=.45 s=0 r=.8 time=1 hole=1 dim=.45 vol=-6.5" },
        { "QUANTUM", "Tunnel Effect",     "gen=1 morph=.35 q=.9 inf=1 chaos=.3 dens=4 cut=4500 a=.2 d=1 s=.6 r=2 flanger=1 reality=1 dim=.55 mx20=1 vol=0" },
        { "QUANTUM", "Heisenberg Lead",   "morph=.7 q=.5 inf=1 dens=3 spread=.3 cut=4000 res=.35 glide=.2 a=.01 d=.4 s=.8 r=.4 time=1 dim=.35 mx00=1 vol=-4" },
        { "QUANTUM", "Planck Rain",       "gen=2 morph=.25 q=1 inf=1 dens=7 spread=.7 cut=8000 a=.001 d=.3 s=0 r=1.5 bpm=120 time=1 hole=1 dim=.55 vol=-7" },
        { "QUANTUM", "Many Worlds",       "morph=.3 q=.7 inf=1 dens=7 spread=1 cut=5000 a=.8 d=2 s=.85 r=4 reality=1 hole=1 zombie=1 dim=.75 vol=-5" },
        { "QUANTUM", "Spooky Action",     "gen=1 morph=.5 q=.6 chaos=.3 dens=2 spread=.4 cut=3000 res=.5 a=.05 d=.8 s=.5 r=1.5 psycho=1 stellar=1 dim=.5 mx24=1 mx21=1 vol=-0.5" },

        // ---- RAVE: hands in the air, feet off the planet --------------------
        { "RAVE", "Hyperdrive Supersaw",  "morph=.72 dens=7 spread=.55 mojo=.35 cut=2800 res=.45 brain=.3 bpm=138 a=.002 d=.3 s=.65 r=.35 zombie=1 time=1 dim=.4 mx31=1 vol=-1" },
        { "RAVE", "Hoover Nebula",        "morph=.72 dens=7 spread=.8 mojo=.4 anti=.15 cut=3500 res=.3 glide=.15 a=.005 d=.4 s=.8 r=.4 zombie=1 dim=.4 mx00=1 vol=-2" },
        { "RAVE", "Laser Cat Stab",       "morph=.8 dens=5 spread=.45 cut=2000 res=.5 fenv=.6 a=.001 d=.2 s=0 r=.3 bpm=140 time=1 hole=1 dim=.4 vol=-2" },
        { "RAVE", "Acid Supernova",       "morph=.66 dens=1 cut=400 res=.8 mojo=.6 fenv=.7 a=.001 d=.18 s=.1 r=.1 glide=.1 bpm=138 time=1 dim=.3 mx31=1 vol=-2" },
        { "RAVE", "Warehouse 9000",       "morph=.95 dens=3 spread=.3 cut=1200 res=.55 brain=.35 mojo=.4 a=.001 d=.25 s=.3 r=.2 bpm=130 psycho=1 dim=.35 vol=0" },
        { "RAVE", "Trance Gate To Mars",  "morph=.7 dens=7 spread=.6 cut=5000 res=.25 a=.002 d=.3 s=.7 r=.6 bpm=138 psycho=1 time=1 hole=1 dim=.5 vol=-8" },
        { "RAVE", "Rave Raccoon",         "gen=1 morph=.4 dens=4 spread=.5 cut=3000 res=.4 fenv=.4 a=.001 d=.25 s=.2 r=.3 bpm=145 zombie=1 time=1 dim=.4 mx31=1 vol=-0.5" },
        { "RAVE", "Big Room Black Hole",  "morph=.75 dens=7 spread=.7 mojo=.3 cut=2500 res=.3 fenv=.35 a=.003 d=.5 s=.6 r=.5 hole=1 zombie=1 dim=.5 vol=-4" },

        // ---- PRISM: psychedelic, light through glass ------------------------
        { "PRISM", "Prism Of Light",        "morph=.5 auto=1 dens=3 spread=.25 cut=2200 res=.5 brain=.2 bpm=64 a=.8 d=2 s=.7 r=3 stellar=1 hole=1 time=1 dim=.65 mx04=1 vol=-7.5" },
        { "PRISM", "Liquid Light Show",     "morph=.5 auto=1 dens=3 spread=.35 cut=1800 res=.55 brain=.3 bpm=72 a=.3 d=1 s=.7 r=2.5 stellar=1 time=1 hole=1 dim=.6 vol=-8" },
        { "PRISM", "Organ In Orbit",        "morph=.38 dens=3 spread=.2 cut=4500 res=.1 mojo=.3 a=.01 d=.3 s=1 r=.3 zombie=1 psycho=1 bpm=60 dim=.45 vol=-3.5" },
        { "PRISM", "Slide Guitar To Venus", "morph=.62 dens=2 spread=.1 mojo=.55 cut=2600 res=.4 glide=.4 a=.02 d=.8 s=.7 r=1.5 time=1 hole=1 dim=.5 mx00=1 vol=-10.5" },
        { "PRISM", "Synth Cathedral",       "morph=.5 dens=5 spread=.4 cut=2800 res=.25 a=1.2 d=2 s=.9 r=5 stellar=1 hole=1 dim=.7 vol=-8" },
        { "PRISM", "Tape Machine Ghost",    "morph=.3 q=.3 chaos=.15 dens=2 spread=.2 cut=2000 res=.2 a=.05 d=1 s=.6 r=2 time=1 zombie=1 dim=.55 mx20=1 vol=0" },
        { "PRISM", "Lunar Lead",            "morph=.75 dens=2 spread=.15 mojo=.4 cut=1600 res=.55 fenv=.45 glide=.18 a=.005 d=.5 s=.6 r=.5 time=1 dim=.35 mx00=1 vol=-1.5" },
        { "PRISM", "Kaleidoscope",          "gen=1 morph=.4 auto=1 dens=4 spread=.6 cut=3500 res=.35 brain=.25 bpm=76 a=.5 d=1.5 s=.7 r=3 stellar=1 reality=1 time=1 hole=1 dim=.65 lsd=1 vol=-9" },

        // ---- OTHER DIMENSION: no further comment ----------------------------
        { "OTHER DIMENSION", "Toaster Mode",          "gen=1 morph=.7 chaos=.4 glitch=.75 dens=1 cut=6000 a=.001 d=.15 s=0 r=.1 bpm=160 psycho=1 dim=.5 mx13=1 vol=-2.5" },
        { "OTHER DIMENSION", "Neighbour Destroyer",   "gen=3 morph=1 dens=7 spread=.8 mojo=1 anti=.55 cut=1600 res=.7 brain=.6 bpm=174 glitch=.3 a=.001 d=.4 s=.9 r=.3 flanger=1 hole=1 dim=.4 vol=-9" },
        { "OTHER DIMENSION", "Jupiter Aligned",       "morph=.15 auto=1 dens=7 spread=.9 q=.6 cut=4000 a=2.5 d=2 s=.9 r=6 hole=1 zombie=1 reality=1 dim=.75 vol=-2" },
        { "OTHER DIMENSION", "Raccoon Meditation",    "gen=2 morph=.15 dens=2 spread=.3 chaos=.1 cut=1800 res=.4 a=1.5 d=2 s=.6 r=5 bpm=60 hole=1 stellar=1 dim=.7 vol=-10.5" },
        { "OTHER DIMENSION", "Moo More Sound",        "gen=1 morph=.55 dens=3 spread=.2 mojo=.4 anti=.15 cut=1300 res=.55 brain=.35 bpm=75 a=.08 d=.6 s=.6 r=.6 zombie=1 dim=.45 mx00=1 mx11=1 vol=-2" },
        { "OTHER DIMENSION", "Built-in LSD Mode",     "morph=.4 lsd=1 auto=1 dens=5 spread=.5 cut=3000 res=.4 a=.3 d=1 s=.8 r=2.5 reality=1 stellar=1 time=1 hole=1 dim=.6 vol=-6.5" },
        { "OTHER DIMENSION", "Works With Coffee",     "morph=.62 dens=2 spread=.2 chaos=.5 cut=3500 res=.3 bpm=172 brain=.25 a=.001 d=.18 s=.2 r=.2 time=1 dim=.35 mx20=1 vol=-1.5" },
        { "OTHER DIMENSION", "Bad Kitty",             "gen=1 morph=.65 dens=1 glide=.35 cut=2500 res=.6 fenv=.4 a=.03 d=.5 s=.5 r=.5 zombie=1 dim=.35 mx00=1 mx31=1 vol=0" },
        { "OTHER DIMENSION", "47 Existential Crises", "gen=2 morph=.5 chaos=.8 q=1 inf=1 dens=7 spread=.9 cut=2000 res=.5 brain=.5 a=1 d=2 s=.7 r=4 lsd=1 hole=1 reality=1 psycho=1 dim=.8 vol=-12" },
        { "OTHER DIMENSION", "100% Gluten Free",      "morph=0 dens=1 q=0 cut=18000 res=0 mojo=0 a=.01 d=.5 s=.8 r=.5 vol=-4" },
        { "OTHER DIMENSION", "Mind Control (v2 Preview)", "gen=1 morph=.3 dens=1 anti=.5 cut=4000 res=.3 brain=.5 bpm=40 a=.5 d=1 s=.8 r=2 psycho=1 hole=1 dim=.6 mx03=1 mx13=1 vol=-12" },
        { "OTHER DIMENSION", "Foehn Over Dachstein",  "gen=2 morph=.4 dens=4 spread=.6 chaos=.3 cut=1500 res=.3 brain=.2 bpm=50 a=2 d=2 s=.8 r=5 hole=1 flanger=1 dim=.65 vol=-10" },
    };

    const std::map<juce::String, juce::String>& keyMap()
    {
        static const std::map<juce::String, juce::String> m {
            { "gen", ids::generator }, { "morph", ids::morph }, { "auto", ids::morphAuto },
            { "q", ids::quantum }, { "inf", ids::infinity }, { "chaos", ids::chaos },
            { "glitch", ids::glitch }, { "spread", ids::spread }, { "mojo", ids::mojo },
            { "bpm", ids::bpm }, { "anti", ids::antiReality }, { "dens", ids::density },
            { "brain", ids::brainwave }, { "cut", ids::frequency }, { "res", ids::selfLoop },
            { "a", ids::attack }, { "d", ids::decay }, { "s", ids::sustain }, { "r", ids::release },
            { "fenv", ids::filterEnv }, { "glide", ids::glide },
            { "time", ids::fxTime }, { "hole", ids::fxHole }, { "zombie", ids::fxZombie },
            { "stellar", ids::fxStellar }, { "flanger", ids::fxFlanger }, { "psycho", ids::fxPsycho },
            { "reality", ids::fxReality }, { "dim", ids::dimension }, { "lsd", ids::lsd }, { "vol", ids::volume },
        };
        return m;
    }

    struct Library
    {
        std::vector<Preset> list;
        juce::StringArray errors;

        Library()
        {
            juce::StringArray seen;
            for (const auto& t : table)
            {
                Preset p { t.category, t.name, defaultAuthor, {} };

                if (! categories.contains (p.category))
                    errors.add (p.name + ": unknown category " + p.category);
                if (seen.contains (p.name))
                    errors.add ("duplicate name " + p.name);
                seen.add (p.name);

                for (const auto& token : juce::StringArray::fromTokens (t.spec, " ", {}))
                {
                    if (token.isEmpty()) continue;
                    const auto key = token.upToFirstOccurrenceOf ("=", false, false);
                    const auto val = token.fromFirstOccurrenceOf ("=", false, false);

                    juce::String id;
                    if (key.startsWith ("mx") && key.length() == 4
                        && juce::isPositiveAndBelow (key[2] - '0', matrix::numSources)
                        && juce::isPositiveAndBelow (key[3] - '0', matrix::numTargets))
                        id = key;
                    else if (auto it = keyMap().find (key); it != keyMap().end())
                        id = it->second;

                    if (id.isEmpty() || val.isEmpty() || ! val.containsOnly ("-.0123456789"))
                    {
                        errors.add (p.name + ": bad token '" + token + "'");
                        continue;
                    }
                    p.values.emplace_back (id, val.getFloatValue());
                }
                list.push_back (std::move (p));
            }
        }
    };

    const Library& library() { static const Library lib; return lib; }

    void set (juce::AudioProcessorValueTreeState& s, const juce::String& id, float value)
    {
        if (auto* p = s.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (value));
    }
}

const std::vector<Preset>& all()          { return library().list; }
const juce::StringArray& parseErrors()    { return library().errors; }

std::vector<int> inCategory (const juce::String& category)
{
    std::vector<int> out;
    for (int i = 0; i < (int) all().size(); ++i)
        if (all()[(size_t) i].category == category)
            out.push_back (i);
    return out;
}

float apply (juce::AudioProcessorValueTreeState& s, int index)
{
    const auto& list = all();
    if (! juce::isPositiveAndBelow (index, (int) list.size()))
        return 0.0f;

    for (auto* p : s.processor.getParameters())
        if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (p))
            if (rp->getParameterID() != ids::volume && rp->getParameterID() != ids::sync)
                rp->setValueNotifyingHost (rp->getDefaultValue());

    // "vol" in the table is the preset's level as designed at the default
    // Volume of -6 dB. It becomes a correction relative to that default, so the
    // presets stay loudness-matched while the Volume knob stays the user's.
    float trimDb = 0.0f;
    for (const auto& [id, v] : list[(size_t) index].values)
    {
        if (id == ids::volume)
            trimDb = v - defaultVolumeDb;
        else
            set (s, id, v);
    }
    return trimDb;
}

juce::String catAI (juce::AudioProcessorValueTreeState& s, juce::Random& r)
{
    auto chance = [&r] (float p) { return r.nextFloat() < p ? 1.0f : 0.0f; };

    set (s, ids::generator,   (float) r.nextInt (4));
    set (s, ids::morph,       r.nextFloat());
    set (s, ids::morphAuto,   chance (0.4f));
    set (s, ids::quantum,     r.nextFloat() * 0.8f);
    set (s, ids::infinity,    chance (0.25f));
    set (s, ids::chaos,       r.nextFloat() * 0.6f);
    set (s, ids::glitch,      chance (0.3f) * r.nextFloat() * 0.6f);
    set (s, ids::spread,      r.nextFloat() * 0.8f);
    set (s, ids::mojo,        r.nextFloat() * 0.7f);
    set (s, ids::bpm,         70.0f + r.nextFloat() * 105.0f);
    set (s, ids::antiReality, chance (0.4f) * r.nextFloat() * 0.6f);
    set (s, ids::density,     (float) (1 + r.nextInt (7)));
    set (s, ids::brainwave,   r.nextFloat() * 0.5f);
    set (s, ids::frequency,   400.0f * std::pow (30.0f, r.nextFloat()));
    set (s, ids::selfLoop,    r.nextFloat() * 0.7f);
    set (s, ids::filterEnv,   chance (0.5f) * (r.nextFloat() * 1.2f - 0.4f));
    set (s, ids::glide,       chance (0.2f) * r.nextFloat() * 0.4f);

    const bool pad = r.nextBool();
    set (s, ids::attack,  pad ? 0.3f + r.nextFloat() * 1.5f : 0.001f + r.nextFloat() * 0.02f);
    set (s, ids::decay,   0.1f + r.nextFloat() * 1.5f);
    set (s, ids::sustain, r.nextFloat());
    set (s, ids::release, pad ? 1.0f + r.nextFloat() * 3.0f : 0.05f + r.nextFloat() * 0.5f);

    for (const auto& fx : fxlist::entries)
        set (s, fx.id, chance (0.35f));
    set (s, ids::dimension, 0.3f + r.nextFloat() * 0.5f);
    set (s, ids::lsd, chance (0.15f));

    for (int si = 0; si < matrix::numSources; ++si)
        for (int t = 0; t < matrix::numTargets; ++t)
            set (s, matrix::paramId (si, t), chance (0.12f));

    static const char* thoughts[] {
        "walked across the MOJO knob",
        "knocked the filter off the table",
        "sat on LSD MODE because it was warm",
        "demanded food at an odd BPM",
        "chased the LFO into another dimension",
        "fell asleep on the mod matrix",
        "saw a laser pointer in the spectrum",
        "pushed the reverb into the black hole",
        "is now in charge of your career",
        "rejected 9 patches, kept this one",
        "says this one is the hit",
        "meowed at Jupiter",
        "brought you this sound as a gift",
        "ignored you and made this instead",
        "wants to be credited on the album",
        "landed on all four knobs",
    };
    return juce::String ("CAT AI ") + thoughts[r.nextInt ((int) std::size (thoughts))];
}
}
