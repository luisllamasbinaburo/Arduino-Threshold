# ThresholdLib

Turn numeric samples into an ON/OFF state with a single threshold or hysteresis.

![Threshold — an Arduino library by Luis Llamas](docs/images/cover.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-Threshold/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-Threshold/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](LICENSE)

A noisy signal near a setpoint can switch a state repeatedly. Two limits create a
hysteresis band: switch ON above the upper limit, switch OFF below the lower limit,
and keep the previous state in between. Use the resulting state in your own
control logic, or attach callbacks for each transition.

- **Any numeric input:** integer and floating-point templates.
- **No allocation:** one state, two limits, and three optional function pointers.
- **Synchronous callbacks:** `OnChange`, `OnRising`, and `OnFalling`.
- **No external hardware required:** all included examples use simulated samples.

![The same noisy input with one threshold and with hysteresis](docs/images/hysteresis.svg)

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [How it works](#how-it-works)
- [Examples](#examples)
- [API reference](#api-reference)
- [Platforms and limits](#platforms-and-limits)
- [Tests and diagrams](#tests-and-diagrams)
- [License](#license)

## Quick start

Use any Arduino-compatible board and open Serial Monitor at 9600 baud. No wiring
is needed. This complete sketch prints `OFF`, `OFF`, `ON`, `ON`, `OFF`:

```cpp
#include <ThresholdLib.h>

Threshold<int> level(40, 60);

void setup()
{
    Serial.begin(9600);
    const int samples[] = {20, 50, 61, 50, 39};
    for (unsigned int i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
        Serial.println(level.AddValue(samples[i]) ? "ON" : "OFF");
}

void loop() {}
```

Call `AddValue()` whenever you obtain a new measurement, whether it comes from
`analogRead()`, a sensor library, a calculation, or a communication interface.
The library does not sample inputs or drive outputs itself.

## Installation

**Arduino Library Manager:** search for **ThresholdLib** by Luis Llamas and install
it. The indexed version may lag behind this repository.

**ZIP:** download this repository with **Code > Download ZIP**, then choose
**Sketch > Include Library > Add .ZIP Library** in Arduino IDE.

**PlatformIO:** add this to your existing environment in `platformio.ini`:

```ini
lib_deps =
    https://github.com/luisllamasbinaburo/Arduino-Threshold.git
```

Include `ThresholdLib.h`. There are no additional library dependencies.

## How it works

For `Threshold<int> level(40, 60)`, the initial state is OFF:

| Current state | New sample | Next state |
|---|---|---|
| OFF | Greater than 60 | ON |
| ON | Less than 40 | OFF |
| Either | Between 40 and 60, including both boundaries | Unchanged |

Comparisons are **strict**. Equality never changes the state. A single setpoint,
for example `Threshold<int> level(50)`, uses the same value for both limits and
still retains the previous state at exactly 50.

The constructor sorts its two numeric limits. These both create the same band:
`Threshold<int>(40, 60)` and `Threshold<int>(60, 40)`.

On a transition, the stored state changes first, then `OnChange` runs, followed by
`OnRising` or `OnFalling`. Callbacks run inside `AddValue()` and receive no arguments.
They must be plain functions or non-capturing lambdas. Leave a callback as
`nullptr` to disable it. See [Events](examples/Events/Events.ino).

The state is HIGH when the measurement is high. For an action that should be
active below a limit, use the inverse of the returned state in your application.

## Examples

| Sketch | Demonstrates | Hardware |
|---|---|---|
| [SingleThreshold](examples/SingleThreshold/SingleThreshold.ino) | One setpoint and equality behavior; finite Serial Plotter trace | Board + USB |
| [DoubleThreshold](examples/DoubleThreshold/DoubleThreshold.ino) | Hysteresis with a repeating sample sequence and non-blocking timing | Board + USB |
| [Events](examples/Events/Events.ino) | Change, rising, and falling callbacks | Board + USB |

Serial output uses 9600 baud. For the first two examples, open Serial Plotter to
compare input, limits, and the scaled state. The single-threshold example runs
once during `setup()`; reset the board to replay it.

## API reference

`T` is the numeric sample type, for example `int`, `long`, or `float`.

| Constructor | Meaning |
|---|---|
| `Threshold<T>(T threshold)` | One setpoint; initial state false |
| `Threshold<T>(T threshold, bool state)` | One setpoint and explicit initial state |
| `Threshold<T>(T lowThreshold, T highThreshold)` | Two limits; initial state false |
| `Threshold<T>(T lowThreshold, T highThreshold, bool state)` | Two limits and explicit initial state |

For an explicit initial state, pass `true` or `false`. A second numeric argument
selects the two-limit overload. For floating-point samples, use matching literals,
such as `Threshold<float> level(0.4f, 0.6f)`.

| Method or public field | Purpose |
|---|---|
| `bool AddValue(T value)` | Process one sample, invoke transition callbacks, return the state |
| `bool GetState() const` | Read the last state without processing a sample |
| `T FallThreshold` | Switch OFF strictly below this limit |
| `T RiseThreshold` | Switch ON strictly above this limit |
| `ThresholdAction OnChange` | Called for either transition |
| `ThresholdAction OnRising` | Called on an OFF-to-ON transition |
| `ThresholdAction OnFalling` | Called on an ON-to-OFF transition |

`ThresholdAction` is `void (*)()`. After construction, callbacks are null.

## Platforms and limits

| Platform | CI target |
|---|---|
| Arduino AVR | Uno (`arduino:avr:uno`) |
| ESP8266 | NodeMCU 1.0 (`esp8266:esp8266:nodemcuv2`) |
| ESP32 | Generic ESP32 (`esp32:esp32:esp32`) |
| Other Arduino architectures | Declared compatible; not covered by this CI matrix |
| PC | Native behavior tests and diagrams with a minimal Arduino include shim |

- Each sample requires constant time and no heap allocation. Callback work adds
  to the duration of `AddValue()`.
- Public limits can be changed between samples. Keep `FallThreshold <= RiseThreshold`;
  they are sorted only by the constructor. Changing a limit takes effect on the
  next sample, without immediately changing the state.
- Keep callbacks short. Configure limits and callbacks outside callbacks; do not
  recursively call `AddValue()` on the same object.
- There is no synchronization for shared use between interrupts or tasks.
- Hysteresis reduces switching around a boundary; it does not smooth the samples
  or provide a time-based debounce interval.

## Tests and diagrams

With CMake and a C++ compiler, from the repository root:

```sh
cmake -S extras/test -B build/test -DCMAKE_BUILD_TYPE=Release
cmake --build build/test --config Release
ctest --test-dir build/test -C Release --output-on-failure
```

Tests cover strict comparisons, initial states, reversed limits, floating-point
samples, callback ordering, mutable limits, and repeated header inclusion.
Assertions remain active in Release builds.

The [diagram generator](tools/simulator/README.md) runs the actual library against
the samples plotted above and exports SVGs plus [the numeric trace](docs/images/trace.csv).
CI rebuilds the diagrams, checks that they are reproducible, and compiles every
example for the three target boards.

To compile an example locally with an installed core:

```sh
arduino-cli compile --fqbn arduino:avr:uno --library . --warnings all examples/DoubleThreshold
```

See [CHANGELOG.md](CHANGELOG.md) for version history.

## License

[Apache License 2.0](LICENSE). Copyright Luis Llamas.

Original article: [Arduino Threshold library](https://www.luisllamas.es/libreria-arduino-threshold/).
