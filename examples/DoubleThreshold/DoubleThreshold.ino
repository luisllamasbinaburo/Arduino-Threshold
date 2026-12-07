// Copyright (c) 2017 Luis Llamas. Licensed under Apache-2.0.
#include <ThresholdLib.h>

Threshold<int> threshold(40, 60);
const int samples[] = {20, 45, 51, 49, 61, 58, 51, 49, 41, 39};
unsigned int sampleIndex = 0;
unsigned long previousSample = 0;

void setup()
{
    Serial.begin(9600);
}

void loop()
{
    const unsigned long now = millis();
    if (now - previousSample < 250) return;
    previousSample = now;
    const int input = samples[sampleIndex];
    sampleIndex = (sampleIndex + 1) % (sizeof(samples) / sizeof(samples[0]));
    // ON above 60, OFF below 40; retain the state between those limits.
    Serial.print(input);
    Serial.print(' ');
    Serial.print(40);
    Serial.print(' ');
    Serial.print(60);
    Serial.print(' ');
    Serial.println(threshold.AddValue(input) ? 100 : 0);
}
