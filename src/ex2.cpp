#include "Arduino.h"

#define LIGHT_SENSOR_PIN 33

static unsigned long lastPrintTime = 0;

void setup(void)
{
    Serial.begin(115200);
    analogReadResolution(12);
}

void loop(void)
{
    unsigned long now = millis();
    if (now - lastPrintTime < 1000)
        return;

    lastPrintTime = now;

    int minimum = 4095;
    int maximum = 0;
    long sum = 0;

    for (int sample = 0; sample < 10; ++sample)
    {
        int value = analogRead(LIGHT_SENSOR_PIN);
        if (value < minimum)
            minimum = value;
        if (value > maximum)
            maximum = value;
        sum += value;
    }

    int average = (sum + 5) / 10;
    Serial.printf("min=%d max=%d avg=%d\n", minimum, maximum, average);
}
