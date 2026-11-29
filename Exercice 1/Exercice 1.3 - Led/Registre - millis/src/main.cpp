#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))

bool ledState = false;
unsigned long previousMillis = 0;

void setup()
{
    // Pin 13 (PB7): output, LED initially off.
    ClrBit(PORTB, PB7);
    SetBit(DDRB, PB7);
}

void loop()
{
    unsigned long currentMillis = millis();

    // Change the LED state every 500 ms.
    if (currentMillis - previousMillis >= 500)
    {
        previousMillis = currentMillis;
        ledState = !ledState;

        if (ledState)
            SetBit(PORTB, PB7);
        else
            ClrBit(PORTB, PB7);
    }
}
