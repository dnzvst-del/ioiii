# IOIII Wolf Amp — DnZ Prodex

A compact guitar-drive VST3 plugin project built with JUCE and CMake.

## Controls
- **Drive:** adds saturation and distortion.
- **Tone:** blends darker low-frequency character with brighter signal.
- **Output:** final output level.
- **Gate:** simple input noise gate threshold.

## Build
The GitHub Actions workflow builds the Windows VST3 automatically on pushes to `main` or `master`, and can also be started manually from the **Actions** tab using **Build IOIII Wolf Amp VST3 → Run workflow**.

The build downloads JUCE 8.0.6 through CMake FetchContent. After a successful run, download the VST3 artifact from the workflow run's **Artifacts** section.

## Local build
```bash
cmake -S . -B build
cmake --build build --config Release --target IOIII_WolfAmp_VST3
```

## Project
- C++17 / JUCE
- VST3 and Standalone formats
- Dark green custom interface with abstract wolf/eye emblem
- Plugin state saved through JUCE APVTS
