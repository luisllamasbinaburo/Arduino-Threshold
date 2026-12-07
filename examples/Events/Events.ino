// Copyright (c) 2017 Luis Llamas. Licensed under Apache-2.0.
#include <ThresholdLib.h>

Threshold<int> threshold(40, 60);

void onChange() { Serial.print("Changed: "); }
void onRising() { Serial.println("ON"); }
void onFalling() { Serial.println("OFF"); }

void setup()
{
    Serial.begin(9600);
    threshold.OnChange = onChange;
    threshold.OnRising = onRising;
    threshold.OnFalling = onFalling;
    const int samples[] = {20, 50, 61, 50, 39};
    for (unsigned int i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i)
        threshold.AddValue(samples[i]);
    // Prints "Changed: ON" followed by "Changed: OFF".
}

void loop() {}
