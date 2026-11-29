#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

bool ledState = false;
bool buttonState = false;
bool lastReading = false;
unsigned long lastChange = 0;

void setup()
{
    Serial.begin(115200);

    // Pin 2 (PE4): input with an external pull-up resistor.
    ClrBit(DDRE, PE4);
    ClrBit(PORTE, PE4);

    // Pin 13 (PB7): output, LED initially off.
    ClrBit(PORTB, PB7);
    SetBit(DDRB, PB7);

    Serial.println("System ready");
}

void loop()
{
    // A pressed button reads LOW.
    bool reading = !TestBit(PINE, PE4);
    unsigned long now = millis();

    if (reading != lastReading)
        lastChange = now;

    // Accept a new state after 50 ms without a change.
    if (now - lastChange >= 50 && reading != buttonState)
    {
        buttonState = reading;

        if (buttonState)
        {
            ledState = !ledState;

            if (ledState)
                SetBit(PORTB, PB7);
            else
                ClrBit(PORTB, PB7);

            Serial.println(ledState ? "LED ON" : "LED OFF");
        }
    }

    lastReading = reading;
}
