#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

#define ATmega328pByte 16
#define ATmega328pMaxFrequency 16000000
#define ATmega328pCS 1024

void set_led_pin() 
{
    SetBit(DDRB, PB7); // Configure PB7 (Arduino Mega pin 13) as an output
    ClrBit(PORTB, PB7); // Set PB7 to LOW to turn off the LED
}

void set_clock_prescale() {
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

void set_wgm_mode() {
    // Set the Waveform Generation Mode to CTC
    // CTC = Clear Timer on Compare Match
    // WGM13:WGM10 = 0100
    // The counter counts from 0 to the value stored in OCR1A
    // When a compare match occurs, the OCF1A flag is set
    // The counter automatically returns to zero on the next timer tick

    ClrBit(TCCR1B, WGM13); // 0
    SetBit(TCCR1B, WGM12); // 1
    ClrBit(TCCR1A, WGM10); // 0
    ClrBit(TCCR1A, WGM11); // 0
}

void set_TCNT1(){
    // Initialize the timer counter to zero
    TCNT1 = 0;
}

void set_OCR1A(){
    // One half-period requires 15625 / 2 = 7812.5 ticks
    // Integer division truncates the result to 7812 ticks
    // The counter starts at zero, so OCR1A = 7812 - 1 = 7811
    // Compare match interval = (OCR1A + 1) / 15625
    // Compare match interval = 0.499968 s

    OCR1A = (ATmega328pMaxFrequency / (ATmega328pCS)) / 2 - 1;
}

void setup() {
    Serial.begin(115200);

    set_led_pin(); // Configure Arduino Mega pin 13 as an output
    set_clock_prescale(); // Set the timer prescaler to 1024

    // LED ON time = approximately 0.5 s
    // LED OFF time = approximately 0.5 s
    // Full blinking period = approximately 1 s
    // Required ticks per half-period = 7812.5
    // Integer division truncates the result to 7812 ticks
    // CTC mode automatically resets the counter after each compare match
    // Polling is used to detect compare matches without interrupts

    set_wgm_mode(); // Configure Timer 1 in CTC mode
    set_TCNT1(); // Initialize the timer counter to zero
    set_OCR1A(); // Set the Output Compare Register A to 7811
}

bool value = false; // Store the current LED state, initially OFF

void loop() {
    if(TestBit(TIFR1, OCF1A))
    {
        // Detect a compare match by polling the OCF1A flag

        value = !value; // Toggle the LED state

        SetBit(TIFR1, OCF1A); // Clear the compare match flag by writing a logical 1

        // No manual counter reload is required in CTC mode
    }

    if(value)
    {
        SetBit(PORTB, PB7); // Turn on the LED
    }
    else
    {
        ClrBit(PORTB, PB7); // Turn off the LED
    }
}