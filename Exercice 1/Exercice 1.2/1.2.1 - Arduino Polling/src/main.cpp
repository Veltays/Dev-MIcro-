#include <Arduino.h>
#include "led_driver.h"
#include "button_driver.h"



#define ledpin 13
#define Buttonpin 2

LedDriver led(ledpin); // Set up the LED.
ButtonDriver button(Buttonpin); // Set up the button.

bool buttonState = false;
bool lastReading = false;
unsigned long lastChange = 0;

void setup() {
    Serial.begin(115200);
    pinMode(led.led, OUTPUT);
    digitalWrite(led.led, LOW);
    pinMode(button.button, INPUT);
}

void loop() {

    // A pressed button reads LOW with the external pull-up.
    bool reading = button.GetCurrentValue() == LOW;
    unsigned long now = millis();

    if (reading != lastReading)
        lastChange = now;

    // Accept a new state after 50 ms without a change.
    if (now - lastChange >= 50 && reading != buttonState) {
        buttonState = reading;
        if (buttonState)
            led.led_toggle(0);
    }

    lastReading = reading;
}
