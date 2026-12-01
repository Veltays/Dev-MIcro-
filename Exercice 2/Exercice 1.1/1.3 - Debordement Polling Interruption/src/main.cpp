#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

#define ATmega328pByte 16
#define ATmega328pMaxFrequency 16000000
#define ATmega328pCS 1024


volatile bool value = false; // Store the current LED state, initially OFF



ISR(TIMER1_OVF_vect)
{
    value = !value;      // Toggle the LED state after each overflow
    set_TCNT1();         // Reload the timer counter to 57724
    SetBit(TIFR1, TOV1); // Clear the overflow flag by writing a logical 1
}

void set_led_pin()
{
    SetBit(DDRB, PB7); // Configure PB7 (Arduino Mega pin 13) as an output
    ClrBit(PORTB, PB7); // Set PB7 to LOW to turn off the LED
}

void set_clock_prescale()
{
    // Set the Timer 1 prescaler to 1024
    // By modifying the CS12, CS11 and CS10 bits in the TCCR1B register
    // 1024 = 101
    // 256  = 100
    // 64   = 011
    // 8    = 010
    // 1    = 001

    SetBit(TCCR1B, CS12); // 1
    ClrBit(TCCR1B, CS11); // 0
    SetBit(TCCR1B, CS10); // 1

    // Timer frequency = 16000000 / 1024 = 15625 Hz
    // Timer tick duration = 1 / 15625 = 0.000064 s = 64 us
}

void set_wgm_mode()
{
    // Set the Waveform Generation Mode to Normal mode
    // By modifying the WGM13, WGM12, WGM11 and WGM10 bits
    // In the TCCR1A and TCCR1B registers
    // Normal mode = 0000 (WGM13:WGM10)
    // The 16-bit counter counts up to its maximum value (65535)
    // It then overflows and returns to zero

    ClrBit(TCCR1B, WGM13); // 0
    ClrBit(TCCR1B, WGM12); // 0
    ClrBit(TCCR1A, WGM10); // 0
    ClrBit(TCCR1A, WGM11); // 0
}

void set_TCNT1()
{
    // Set the initial timer counter value to 57724
    // The counter counts from 57724 to 65535 before overflowing
    // One half-period requires 15625 / 2 = 7812.5 ticks
    // Integer division truncates this value to 7812 ticks
    // Initial counter value = 65536 - 7812 = 57724

    TCNT1 = (1UL << ATmega328pByte) - ((ATmega328pMaxFrequency / (ATmega328pCS)) / 2);

    // 1UL represents an unsigned long integer constant (32 bits on AVR)
    // The << operator shifts the value 1 to the left by 16 bits
    // This produces 65536, which is equivalent to 2^16
}

void set_TIMSK1()
{
    SetBit(TIMSK1, TOIE1); // Enable Timer 1 overflow interrupt
}

void setup()
{
    Serial.begin(115200);

    set_led_pin();        // Configure Arduino Mega pin 13 as an output
    set_clock_prescale(); // Set the timer prescaler to 1024

    // LED ON time = approximately 0.5 s
    // LED OFF time = approximately 0.5 s
    // Full blinking period = approximately 1 s
    // Required ticks = 15625 / 2 = 7812.5 ticks
    // Integer division truncates the result to 7812 ticks

    set_wgm_mode(); // Configure Timer 1 in Normal mode
    set_TCNT1();    // Initialize the timer counter to 57724

    set_TIMSK1(); // Enable Timer 1 overflow interrupt
}


void loop()
{

    if (value)
    {
        SetBit(PORTB, PB7); // Turn on the LED
    }
    else
    {
        ClrBit(PORTB, PB7); // Turn off the LED
    }
}