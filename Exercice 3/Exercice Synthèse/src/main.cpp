#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))






void set_prescaler_timer()
{
    // Set the prescaler to 8

    // this mean that we will have 16MHz / 8 = 2MHz frequency for the timer, which means that the timer will increment every 0.5us




    ClrBit(TCCR1B,CS12);    // 0
    SetBit(TCCR1B,CS11);    // 1
    ClrBit(TCCR1B,CS10);    // 0



    // CS12 CS11 CS10
    // 0     0    0     = Prescaler = Arret
    // 0     0    1     = Prescaler = 1
    // 0     1    0     = Prescaler = 8
    // 0     1    1     = Prescaler = 64
    // 1     0    0     = Prescaler = 256
    // 1     0    1     = Prescaler = 1024
    // 1     1    0     = Prescaler = External clock on T1 pin (falling edge)
    // 1     1    1     = Prescaler = External clock on T1 pin (rising edge)

}


void set_waveform_generation_mode(){



    // Set the waveform generation mode to CTC (Clear Timer on Compare Match)
    
    ClrBit(TCCR1B,WGM13);    // 0
    ClrBit(TCCR1B,WGM12);    // 0
    SetBit(TCCR1A,WGM11);    // 1
    ClrBit(TCCR1A,WGM10);    // 0



    // WGM13 WGM12 WGM11 WGM10
    // 0     0     1     0     = CTC


}




void set_OCCR1A_value(uint16_t value){

    // Set the Output Compare Register A value

    OCR1A = value;

}




void  set_compare_output_mode(){


    // set the compared mode output to toggle on compare match 
    // here, we want to invert the output pin at every period 


    ClrBit(TCCR1A,COM1A1);    // 0
    SetBit(TCCR1A,COM1A0);    // 1


    // COMA1 COMA0
    // 0     0     = Normal port operation, OC1A/OC1
    // 0     1     = Toggle OC1A/OC1B on Compare Match
    // 1     0     = Clear OC1A/OC1B on Compare Match (Set output to low level)
    // 1     1     = Set OC1A/OC1B on Compare Match (Set output to high level)


}


void setup()
{
    Serial.begin(9600);

    // Timer configuration

    //set Prescaler to 8
    set_prescaler_timer();
    set_OCCR1A_value(65535); // Set the Output Compare Register A value to 65535
    set_waveform_generation_mode();
    set_compare_output_mode();




    // ADC Configuration
    
    

}

void loop()
{

   
}