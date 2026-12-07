#include "ThresholdLib.h"
#include "ThresholdLib.h" // Regression: definitions must remain inside the guard.
#include <cstdlib>
#include <iostream>
#include <string>

static std::string events;
static void changed() { events += 'C'; }
static void rising() { events += 'R'; }
static void falling() { events += 'F'; }

static void check(bool passed, const char* message)
{
    if (!passed) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

int main()
{
    Threshold<int> single(10);
    check(!single.GetState(), "default initial state is false");
    check(single.OnChange == nullptr && single.OnRising == nullptr && single.OnFalling == nullptr,
          "callbacks default to null");
    check(!single.AddValue(10), "equality retains false state");
    check(single.AddValue(11), "strictly above turns on");
    check(single.AddValue(10), "equality retains true state");
    check(!single.AddValue(9), "strictly below turns off");

    Threshold<int> hysteresis(20, 10); // Constructor normalizes the order.
    check(hysteresis.FallThreshold == 10 && hysteresis.RiseThreshold == 20,
          "reversed constructor limits are sorted");
    hysteresis.OnChange = changed;
    hysteresis.OnRising = rising;
    hysteresis.OnFalling = falling;
    const int samples[] = {5, 10, 15, 20, 21, 20, 15, 10, 9};
    const bool expected[] = {false, false, false, false, true, true, true, true, false};
    for (unsigned i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
        check(hysteresis.AddValue(samples[i]) == expected[i], "hysteresis sample trace");
    check(events == "CRCF", "change callback precedes edge callback, once per transition");

    Threshold<float> decimal(0.25f, 0.75f, true);
    check(decimal.GetState() && decimal.AddValue(0.5f), "explicit true state persists in band");
    check(!decimal.AddValue(0.2f) && decimal.AddValue(0.8f), "floating-point input");
    Threshold<int> initiallyOn(10, true);
    check(initiallyOn.GetState(), "single threshold initial-state overload");
    initiallyOn.FallThreshold = 3;
    initiallyOn.RiseThreshold = 7;
    check(initiallyOn.AddValue(5) && !initiallyOn.AddValue(2), "mutable limits");
    std::cout << "Threshold behavior and double-inclusion regression passed.\n";
}
