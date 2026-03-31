# Tuning Explorer VST3 — Build Instructions

## Prerequisites

### All platforms
- **CMake** >= 3.22 — https://cmake.org/download/
- **Git**

### macOS
- **Xcode** >= 14 (includes Clang and the macOS SDK)
- Install Xcode Command Line Tools: `xcode-select --install`

### Windows
- **Visual Studio 2022** (Community is free) with the "Desktop development with C++" workload

---

## 1. Clone the project and fetch JUCE

```bash
cd TuningExplorer
git init
git submodule add https://github.com/juce-framework/JUCE.git JUCE
git submodule update --init --recursive
```

Alternatively, download JUCE from https://juce.com/get-juce/ and unzip it as TuningExplorer/JUCE/.

---

## 2. Configure with CMake

### macOS
```bash
cmake -B build -G Xcode
```

### Windows (Visual Studio)
```bash
cmake -B build -G "Visual Studio 17 2022" -A x64
```

### Ninja (cross-platform, faster)
```bash
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
```

---

## 3. Build

```bash
cmake --build build --config Release
```

---

## 4. Locate the built VST3

### macOS
```
build/TuningExplorer_artefacts/Release/VST3/Tuning Explorer.vst3
```

### Windows
```
build\TuningExplorer_artefacts\Release\VST3\Tuning Explorer.vst3
```

---

## 5. Install the VST3

### macOS
```bash
cp -r "build/TuningExplorer_artefacts/Release/VST3/Tuning Explorer.vst3" \
      ~/Library/Audio/Plug-Ins/VST3/
```

### Windows
Copy to: C:\Program Files\Common Files\VST3\

---

## 6. Test

Use JUCE AudioPluginHost, Carla, or any VST3-compatible DAW.
For Audacity routing: use BlackHole (macOS) or VB-Cable (Windows) as a virtual audio cable.

---

## Troubleshooting

| Problem | Fix |
|---|---|
| CMake can't find JUCE | Check that JUCE/CMakeLists.txt exists |
| createPluginFilter linker error | Ensure PluginProcessor.cpp is in target_sources |
| Plugin doesn't appear in DAW | Rescan plugins; confirm .vst3 is in the correct folder |
| Build fails with C++17 errors | Check VS toolset is >= v143 |
