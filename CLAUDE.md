# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

**Emu Tone Matrix** is a cross-platform JUCE-based audio synthesizer application. It presents a 16×16 clickable grid where each column is a sequencer step and each row maps to a pitch in a C Pentatonic Major scale. When playing, the sequencer advances column by column and triggers sine wave voices for all active cells in the current column.

## Build Instructions

Requires CMake 3.22+ and a C++17-capable compiler. JUCE 7.0.9 is fetched automatically via `FetchContent` — no manual dependency installation needed.

```bash
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

For a debug build:
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

The built application binary lands inside `build/`. There is no install step. The `build/` directory is gitignored.

There are currently no automated tests or linting pipelines.

## Architecture

The app is a single `AudioAppComponent` window. The key data flow:

```
User click → ToneMatrixGrid (stores bool[16][16] state)
                   ↓
Sequencer (juce::Timer) ticks at 60000/(BPM×4) ms intervals
                   ↓
MainComponent::onSequencerTick(col) iterates rows,
calls synth.noteOn() for each active cell
                   ↓
SineWaveVoice renders audio → stereo output
```

### Component Responsibilities

| File | Role |
|---|---|
| `Main.cpp` | JUCE app entry point; creates the top-level `DocumentWindow` |
| `MainComponent.h/cpp` | Central hub — owns `ToneMatrixGrid`, `Sequencer`, and `juce::Synthesiser`; handles audio callbacks and UI layout (560×620 px, non-resizable) |
| `ToneMatrixGrid.h` | 16×16 UI grid; tracks cell state; fires `onCellToggled` callback on mouse interaction |
| `Sequencer.h` | Wraps `juce::Timer`; converts BPM to tick interval; fires `onTick(column)` callback |
| `SineWaveVoice.h` | `juce::SynthesiserSound` + `juce::SynthesiserVoice` pair; sine oscillator with ADSR (5 ms attack, 300 ms decay, 0% sustain, 50 ms release); 16 voices |

### Musical Mapping

Rows are mapped to 16 pitches of a **C Pentatonic Major** scale spanning C4–C7 (notes: C, D, E, G, A). Row 0 = highest pitch (C7), Row 15 = lowest (C4).

## Code Conventions

- `#pragma once` for all header guards.
- All JUCE component classes end with `JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR`.
- Utility classes (`Sequencer`, `SineWaveVoice`, `ToneMatrixGrid`) are header-only.
- Callbacks between components use `std::function<>` members set by `MainComponent`.
- PascalCase for class names; camelCase for methods and variables.
- Color constants are `0xAARRGGBB` hex literals (dark teal theme: bg `0xff0d2020`, accent `0xff00e5b4`).
