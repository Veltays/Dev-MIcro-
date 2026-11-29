#include <Arduino.h>
#include <avr/interrupt.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

#define LED_PIN 13
#define BUTTON_PIN 3

bool ledState = false;
volatile bool buttonPressed = false;

unsigned long lastInterrupt = 0;

// Handle the button interrupt.
ISR(INT5_vect)
{
    unsigned long now = millis();
    if (now - lastInterrupt >= 50)
    {
        buttonPressed = true;
        lastInterrupt = now;
    }
}

void setup()
{
    Serial.begin(115200);
    cli();

    // Set up the button.
    // DDRE controls the pin direction on port E.
    // Configure PE5 (button) as an input.
    ClrBit(DDRE, PE5); //! xx0x xxxx

    // The button uses an external pull-up resistor.
    ClrBit(PORTE, PE5); //! xx0x xxxx

    // Set up the LED.
    // DDRB controls the pin direction on port B.
    // PB7 is connected to the built-in LED on pin 13.
    ClrBit(PORTB, PB7);
    SetBit(DDRB, PB7); //! 1xxx xxxx

    // Trigger the button interrupt on a falling edge.
    // Set ISC51:ISC50 to 10 in EICRB.
    //! xxxx 10xx
    SetBit(EICRB, ISC51);
    ClrBit(EICRB, ISC50);

    // Enable INT5 in EIMSK.
    //! xx1x xxxx
    EIFR = (1 << INTF5); // Clear any pending INT5 request.
    lastInterrupt = millis() - 50;
    SetBit(EIMSK, INT5); // Enable the INT5 interrupt.

    // Enable global interrupts.
    sei();

    Serial.println("System ready");
}

void loop()
{
    // Read and clear the flag as one operation.
    cli();
    bool pressed = buttonPressed;
    buttonPressed = false;
    sei();

    if (pressed)
    {
        ledState = !ledState;

        if (ledState)
            SetBit(PORTB, PB7);
        else
            ClrBit(PORTB, PB7);

        Serial.println(ledState ? "LED ON" : "LED OFF");

    }
} 
