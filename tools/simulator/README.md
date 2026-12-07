# Threshold diagram generator

This PC program feeds deterministic samples through the real `ThresholdLib.h`.
It writes `hysteresis.svg` and its underlying `trace.csv`. The editorial README
cover is maintained separately as `docs/images/cover.svg`.
The empty Arduino header in `extras/test` replaces the hardware include; it does
not replace the threshold implementation. No Arduino board is needed.

From the repository root, with CMake and a C++17 compiler:

```sh
cmake -S tools/simulator -B build/simulator -DCMAKE_BUILD_TYPE=Release
cmake --build build/simulator --config Release
```

Linux/macOS:

```sh
./build/simulator/threshold_diagrams docs/images
```

Windows with Visual Studio:

```powershell
.\build\simulator\Release\threshold_diagrams.exe docs/images
```

Files are deterministic; CI regenerates them and checks for differences.
