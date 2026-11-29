#include <Arduino.h>
#include "led_driver.h"
#include "button_driver.h"

#define ledpin 13
#define Buttonpin 2

LedDriver led(ledpin);
ButtonDriver button(Buttonpin);

volatile bool buttonPressed = false;
unsigned long lastInterrupt = 0;

void button_press() {
    // Ignore edges that are less than 50 ms apart.
    unsigned long now = millis();
    if (now - lastInterrupt >= 50) {
        buttonPressed = true;
        lastInterrupt = now;
    }
}

void setup() {
    Serial.begin(115200);

    pinMode(ledpin, OUTPUT);
    digitalWrite(ledpin, LOW);

    button.begin();
    lastInterrupt = millis() - 50;
    button.setInterrupt(button_press, FALLING);

    Serial.println("Setup complete.");

}

void loop() {
    // Read and clear the flag without losing an interrupt between both steps.
    noInterrupts();
    bool pressed = buttonPressed;
    buttonPressed = false;
    interrupts();

    if (pressed)
        led.led_toggle(0);
}
