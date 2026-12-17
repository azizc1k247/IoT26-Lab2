#include "Arduino.h"

#define BUTTON_PIN 25
#define RED_LED_PIN 26
#define GREEN_LED_PIN 27
#define YELLOW_LED_PIN 12
#define BLUE_LED_PIN 14

static uint8_t pressCount = 0;
static bool lastButtonState = false;
static bool stableButtonState = false;
static unsigned long lastDebounceTime = 0;

static const unsigned long DEBOUNCE_DELAY_MS = 30;

void updateLeds(void)
{
    digitalWrite(RED_LED_PIN, pressCount >= 1 ? HIGH : LOW);
    digitalWrite(GREEN_LED_PIN, pressCount >= 2 ? HIGH : LOW);
    digitalWrite(YELLOW_LED_PIN, pressCount >= 3 ? HIGH : LOW);
    digitalWrite(BLUE_LED_PIN, pressCount >= 4 ? HIGH : LOW);
}

void setup(void)
{
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(YELLOW_LED_PIN, OUTPUT);
    pinMode(BLUE_LED_PIN, OUTPUT);
    updateLeds();
}

void loop(void)
{
    bool reading = digitalRead(BUTTON_PIN) == HIGH;

    if (reading != lastButtonState)
        lastDebounceTime = millis();

    lastButtonState = reading;

    if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS &&
        reading != stableButtonState)
    {
        stableButtonState = reading;

        if (stableButtonState)
        {
            pressCount = (pressCount + 1) > 4 ? 0 : pressCount + 1;
            updateLeds();
            Serial.printf("count=%u\n", pressCount);
        }
    }
}
