#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

void set_pin_to_output(){
    //! The Data Direction Register (DDR) is used to configure the direction of the pins on a microcontroller. 
    //! In this case, we want to set the pin connected to OC1A (Arduino Mega pin 11) as an output pin. 
    //! This allows us to generate a square wave signal on that pin.
    SetBit(DDRB, PB5); // Configure OC1A (Arduino Mega pin 11) as output
}




void set_WaveForm_Mode_To_CTC(){
    //! The WaveForm Generation Mode (WGM) bits are located in two different registers: TCCR1A and TCCR1B. 
    //! The WGM bits are used to select the mode of operation for Timer 1. 
    //! In this case, we want to set the timer to CTC (Clear Timer on Compare Match) mode, which is represented by the binary value 0100.
    //? this mode allows the timer to count up to a specified value declared in the OCR1A register, and then reset to zero


    ClrBit(TCCR1B, WGM13); // 0
    SetBit(TCCR1B, WGM12); // 1
    ClrBit(TCCR1A, WGM11); // 0
    ClrBit(TCCR1A, WGM10); // 0
}





void make_OC1A_toggle_on_compare_match(){
    //! The Compare Output Mode (COM) bits are used to configure the behavior of the output pin when a compare match occurs. 
    //! In this case, we want to set the COM1A0 bit to 1, which will toggle the OC1A pin on each compare match. 
    //! This allows us to generate a square wave signal on the OC1A pin.
    // so each time we get to the desired value, the output inverts its state, creating a square wave signal.
    ClrBit(TCCR1A, COM1A1);
    SetBit(TCCR1A, COM1A0);
}




void set_OCR1A(){
    //! the OCR1A register is used to specify the value that the timer will count up to before resetting to zero.
    //! In this case, we want to set the OCR1A register to 9, which corresponds to a half-period of 5 us (10 ticks) for a timer frequency of 2 MHz (16 MHz / 8 prescaler).
    //? we can simply use the name 'OCR1A' wich is defined in the arduino lib
    
    OCR1A = 9; // Set the compare match value for a half-period of

}




void set_prescaler_to_8(){
    //! The prescaler is used to divide the clock frequency of the microcontroller, which affects the speed at which the timer counts. 
    //! In this case, we want to set the prescaler to 8, which means that the timer will count at a frequency of 2 MHz (16 MHz / 8). 
    //! This allows us to generate a square wave signal with a period of 10 us (5 us high and 5 us low).
    //? we can simply use the name 'TCCR1B' wich is defined in the arduino lib

    ClrBit(TCCR1B, CS12);
    SetBit(TCCR1B, CS11);
    ClrBit(TCCR1B, CS10);
}

void setup()
{
    Serial.begin(115200);

    TCCR1A = 0; // Reset control register A
    TCCR1B = 0; // Stop Timer 1
    TCNT1 = 0;  // Reset the counter

    set_pin_to_output();
    set_WaveForm_Mode_To_CTC();
    make_OC1A_toggle_on_compare_match();
    set_OCR1A();
    set_prescaler_to_8();
}

void loop()
{
}
