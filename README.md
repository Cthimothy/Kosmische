# KOSMISCHE

![Kosmische screenshot](docs/screenshot.png)

A Berlin School synthesizer with a 16-step sequencer, in the spirit of the mid-70s
sequenced electronic music of Tangerine Dream and Klaus Schulze.
VST3, CLAP and standalone, for Windows 11.

## What's inside

- **Sequencer voice**: 3 oscillators (saw / square / triangle / pulse, organ-footage ranges 32'–2'),
  noise, glide, a resonant 4-pole transistor-ladder low-pass filter with drive, and two analog-style
  contour generators.
- **String ensemble**: polyphonic string machine / choir pads with the classic swirling ensemble
  chorus and tape-replay "wow". Played by your keys.
- **Sequential controller**: 16 steps, each with pitch, gate and ratchet (1–4 repeats), with
  incandescent step lamps. Tempo, rate, length, direction (forward / backward / ping-pong / random),
  gate length, octave and a RANDOM button that writes a new pattern in a chosen minor-family scale.
- **Effects**: phaser → tape echo (tempo-locked, wow & flutter, saturating repeats) → reverb.

## Playing it

The classic Berlin setup: **hold a chord**. The ensemble plays the chord and the
**lowest key transposes the sequence**, which starts running as soon as you press a key.

- **LATCH** (on by default) keeps the sequence going after you let go. Switch LATCH or RUN off to stop it.
- **RUN** runs the sequence continuously, with no keys needed. Keys still transpose it.
- **SYNC** follows Bitwig's tempo; with RUN on as well, it starts and stops with Bitwig's transport.
- **KEYS → Play voice** turns the sequencer voice into an ordinary mono synth for leads and bass lines.
- Turn **CUTOFF**, **EMPHASIS** and **CONTOUR AMT** slowly while a sequence runs. That's the sound.
- Double-click any knob to reset it. Hover over anything for a tooltip.
- The window can be resized from its bottom-right corner.

## Building

Requirements: Visual Studio 2022 Build Tools (C++), CMake 3.22+, Git.

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release --target Kosmische_VST3 Kosmische_CLAP Kosmische_Standalone
```

Then run `install.ps1` from an administrator PowerShell to copy the plugins to
`C:\Program Files\Common Files\VST3` and `...\CLAP`.

Tests: `KosmischeRender` renders every preset to WAV and snapshots the UI;
`KosmischeHostTest <path to .vst3>` loads the built plugin like a DAW and checks it makes sound.

## License

Kosmische is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License, version 3 (see [LICENSE](LICENSE)). It comes with no warranty.

Copyright (C) 2026 Cthimothy. It uses JUCE (AGPL v3) and clap-juce-extensions (MIT).
