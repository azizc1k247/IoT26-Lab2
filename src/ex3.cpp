#include "Arduino.h"

#define LIGHT_SENSOR_PIN 33

static unsigned long lastReadTime = 0;
static bool alertActive = false;

void setup(void)
{
    Serial.begin(115200);
    analogReadResolution(12);
}

void loop(void)
{
    unsigned long now = millis();
    if (now - lastReadTime < 300)
        return;

    lastReadTime = now;
    int reading = analogRead(LIGHT_SENSOR_PIN);

    if (!alertActive && reading > 3000)
    {
        alertActive = true;
        Serial.println("ALERT=1");
    }
    else if (alertActive && reading < 2500)
    {
        alertActive = false;
        Serial.println("ALERT=0");
    }
}
