# Digital Whammy

A Digitech Whammy-style pitch-shifting guitar effect plugin, available as **Audio Unit (AU)** and **VST3**.

## Features

- **Expression pedal control** — sweep from dry signal to full pitch interval (0–100%)
- **Whammy intervals** — 2 Oct Up, 1 Oct Up, 5th/4th Up, 2nd/4th/5th Down, 1–2 Oct Down, Dive Bomb (-3 octaves)
- **Harmony modes** — Octave + Dry, 5th + Dry, 4th + Dry (and down variants)
- **Classic mode** — short-buffer dual-head shifter with glitchy, metallic character (original Whammy feel)
- **Chords mode** — longer buffer with smooth Hann crossfades for cleaner polyphonic shifting
- **MIDI CC11** — control the expression pedal from any MIDI controller
- **Mix** — blend wet/dry signal

## Build Requirements

- macOS with Xcode Command Line Tools
- CMake 3.22+
- Internet connection (first build downloads JUCE via CMake FetchContent)

## Build

```bash
cd "/Users/ialmada/Desktop/digital whammy"
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -j
```

## Install Locations

After a successful build with `COPY_PLUGIN_AFTER_BUILD` enabled:

| Format | Location |
|--------|----------|
| **AU** | `~/Library/Audio/Plug-Ins/Components/Digital Whammy.component` |
| **VST3** | `~/Library/Audio/Plug-Ins/VST3/Digital Whammy.vst3` |
| **Standalone** | `build/DigitalWhammy_artefacts/Release/Standalone/Digital Whammy.app` |

Rescan plugins in your DAW after building. In Logic Pro: **Logic Pro → Settings → Plug-in Manager → Reset & Rescan Selection**.

## Usage

1. Insert **Digital Whammy** on a guitar or mono/stereo audio track.
2. Select your target **Interval** (e.g. "1 Oct Up" for the classic Tom Morello sound).
3. Choose **Classic** for single-note glitchy bends, or **Chords** for polyphonic pitch shifting.
4. Drag the **Expression Pedal** up to bend into the interval — toe-down = full shift, heel-up = dry.
5. Use **Mix** to balance wet and dry signals.
6. Map a MIDI expression pedal to **CC11** for hands-free control.

## DSP Overview

The pitch engine uses a dual read-head delay-line shifter — the same fundamental approach as hardware Whammy pedals:

- **Classic**: ~22 ms buffer, hard crossfades, intentional glitch artifacts on head resets
- **Chords**: ~90 ms buffer, Hann-window crossfades for stable chord tracking

Pitch ratio is computed as `2^(semitones × pedal / 12)`, giving smooth bends from unison to the selected interval.

## License

MIT — use freely for personal and commercial projects.
