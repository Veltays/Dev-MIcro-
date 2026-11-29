#include <Arduino.h>

#define LED_PIN 13

bool ledState = false;
unsigned long previousMillis = 0;

void setup()
{
    // Set up the built-in LED.
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
}

void loop()
{
    unsigned long currentMillis = millis();

    // Change the LED state every 500 ms.
    if (currentMillis - previousMillis >= 500)
    {
        previousMillis = currentMillis;
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    }
}
