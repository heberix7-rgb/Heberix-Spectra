# HEBERIX SPECTRA | v0.1 prototype

A JUCE/C++17 Windows VST3 spectrum analyzer prototype with dark graphite UI, lime-green FFT plot, stereo meters, RMS and correlation display. No audio samples are modified.

## Build
Requires CMake 3.22+, Visual Studio 2022 with C++ workload, internet access for JUCE FetchContent, or set `-DJUCE_DIR_LOCAL=...`.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Or push to `main` and download the VST3 bundle from the GitHub Actions artifact.

## What works in this first prototype
- 4096-point Hann-window FFT on GUI timer, logarithmic display 20 Hz-20 kHz
- Stereo peak-hold counters (reset), block RMS and block correlation
- Transparent audio passthrough; mono/stereo float and double callbacks
- Basic dark interface based on original HEBERIX concept

## Not yet implemented
- True Peak, LUFS, crest factor, clipping statistics
- Real A/B presets, routing, M/S, underlay, zoom, frequency cursor
- Configurable FFT size, advanced averaging and independent stereo spectrum
- Full screenshot-matching UI, robust long-term measurements

This is a **first compilable candidate**, not a tested professional release. GitHub Actions and DAW validation are required. The FFT and GUI have not been compiled in this environment.
