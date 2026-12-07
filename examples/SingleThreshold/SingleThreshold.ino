// Copyright (c) 2017 Luis Llamas. Licensed under Apache-2.0.
#include <ThresholdLib.h>

Threshold<int> threshold(150);

void setup()
{
    Serial.begin(9600);
    const int samples[] = {100, 140, 150, 151, 160, 150, 149, 100};
    // Open Serial Plotter at 9600 baud: state is scaled to the input range.
    for (unsigned int i = 0; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        Serial.print(samples[i]);
        Serial.print(' ');
        Serial.print(150);
        Serial.print(' ');
        Serial.println(threshold.AddValue(samples[i]) ? 200 : 0);
    }
}

void loop() {}
