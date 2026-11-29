#include <Arduino.h>
#include <avr/interrupt.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

#define LED_PIN 13
#define BUTTON_PIN 2

bool ledState = false;
volatile bool buttonPressed = false;

unsigned long lastInterrupt = 0;

// Handle the button interrupt.
ISR(INT4_vect)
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
    // Configure PE4 (button) as an input.
    ClrBit(DDRE, PE4); //! xxx0 xxxx

    // Enable the internal pull-up. Connect the button between pin 2 and GND.
    SetBit(PORTE, PE4); //! xxx1 xxxx

    // Set up the LED.
    // DDRB controls the pin direction on port B.
    // PB7 is connected to the built-in LED on pin 13.
    ClrBit(PORTB, PB7);
    SetBit(DDRB, PB7); //! 1xxx xxxx

    // Trigger the button interrupt on a falling edge.
    // Set ISC41:ISC40 to 10 in EICRB.
    //! xxxx xx10
    SetBit(EICRB, ISC41);
    ClrBit(EICRB, ISC40);

    // Enable INT4 in EIMSK.
    //! xxx1 xxxx
    EIFR = (1 << INTF4); // Clear any pending INT4 request.
    lastInterrupt = millis() - 50;
    SetBit(EIMSK, INT4); // Enable the INT4 interrupt.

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
