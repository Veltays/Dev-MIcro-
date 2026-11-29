#include <Arduino.h>

#define LED_PIN 13

void setup()
{
    // Set up the built-in LED.
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);
}

void loop()
{
    // One period: 500 ms on and 500 ms off.
    digitalWrite(LED_PIN, HIGH);
    delay(500);

    digitalWrite(LED_PIN, LOW);
    delay(500);
}
