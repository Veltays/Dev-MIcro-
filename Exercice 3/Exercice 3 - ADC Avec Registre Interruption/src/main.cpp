#include <Arduino.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

#define DELAY_SECOND 1000
#define VREF 5.0
#define THRESHOLD_ALARM  716


volatile uint16_t value_ADC = 0;
volatile bool conversion_done = false;

ISR(ADC_vect)
{
    value_ADC = ADC;
    conversion_done = true;
}


void set_pin_led()
{
    SetBit(DDRB, PB7);  // Configure PB7 as an output for the LED
    ClrBit(PORTB, PB7); // Set PB7 to 0 to turn off the LED
}

void enableADC()
{
    SetBit(ADCSRA, ADEN); // Enable the ADC

    // To enable the ADC, set the ADEN bit to 1
    // To disable the ADC, set the ADEN bit to 0
}

void set_prescaler()
{
    SetBit(ADCSRA, ADPS2);
    SetBit(ADCSRA, ADPS1);
    SetBit(ADCSRA, ADPS0);

    // ADPS2 ADPS1 ADPS0
    // 0     0     0      = Division factor 2
    // 0     0     1      = Division factor 2
    // 0     1     0      = Division factor 4
    // 0     1     1      = Division factor 8
    // 1     0     0      = Division factor 16
    // 1     0     1      = Division factor 32
    // 1     1     0      = Division factor 64
    // 1     1     1      = Division factor 128

    //? In our case, we use a prescaler of 128 to obtain
    // an ADC clock frequency of 16 MHz / 128 = 125 kHz.

    // Why? Because the SAR ADC (Successive Approximation Register)
    // performs a series of comparisons similar to a binary search
    // algorithm to determine the digital value of VIN.

    // It first generates a voltage of 2.5 V (if VREF = 5 V)
    // and compares this voltage with VIN.
    // If VIN is lower, the next test voltage is 1.25 V.
    // If VIN is higher, the next test voltage is 3.75 V.
    // This process continues until all 10 bits are determined.

    // The problem is that the generated voltage needs time
    // to stabilize before each comparison.

    // The datasheet recommends an ADC clock frequency between
    // 50 kHz and 200 kHz for maximum resolution.
    // With a CPU clock of 16 MHz, the only available prescaler
    // that satisfies this condition is 128 (125 kHz).
}

void select_ADC_channel()
{
    // To select the analog input, we configure the MUX bits
    // to select channel 2 (ADC2), as required by the exercise.

    ClrBit(ADCSRB, MUX5);
    ClrBit(ADMUX, MUX4);
    ClrBit(ADMUX, MUX3);
    ClrBit(ADMUX, MUX2);
    SetBit(ADMUX, MUX1);
    ClrBit(ADMUX, MUX0);

    // MUX4 MUX3 MUX2 MUX1 MUX0
    // 0    0    0    0    0       = ADC0
    // 0    0    0    0    1       = ADC1
    // 0    0    0    1    0       = ADC2
    // 0    0    0    1    1       = ADC3
    // 0    0    1    0    0       = ADC4
    // 0    0    1    0    1       = ADC5
    // ...
}

void set_reference_tension()
{
    // We use the ADMUX register to select AVCC
    // as our reference voltage.

    //? We need to measure voltages above 3.5 V.

    // AREF is not used because it requires an external
    // reference voltage.

    // The internal 1.1 V and 2.56 V references are too low
    // to measure voltages above 3.5 V.

    ClrBit(ADMUX, REFS1);
    SetBit(ADMUX, REFS0);

    // REFS1 REFS0
    // 0     0       = AREF, internal VREF turned off
    // 0     1       = AVCC 5 V with external capacitor at AREF pin
    // 1     0       = Internal 1.1 V reference with external capacitor at AREF pin
    // 1     1       = Internal 2.56 V reference with external capacitor at AREF pin
}



void enable_ADC_interrupt()
{
    SetBit(ADCSRA, ADIE); // Enable ADC interrupt
    sei();               // Enable global interrupts
}

void setup()
{
    Serial.begin(9600);

    set_pin_led();
    enableADC();
    set_prescaler();
    select_ADC_channel();
    set_reference_tension();
    enable_ADC_interrupt();
}

void loop()
{
    static unsigned long lastMillis = 0;

    if (millis() - lastMillis >= DELAY_SECOND)
    {
        lastMillis = millis();

        // Start the conversion
        SetBit(ADCSRA, ADSC);
    }

    if (conversion_done)
    {
        conversion_done = false;

        if (value_ADC >= THRESHOLD_ALARM)
            SetBit(PORTB, PB7);
        else
            ClrBit(PORTB, PB7);

        Serial.print("ADC = ");
        Serial.println(value_ADC);

        Serial.print("Vin = ");
        Serial.println(value_ADC * VREF / 1024.0);

        Serial.print("LED = ");
        Serial.println(TestBit(PORTB, PB7) ? "ON" : "OFF");

        Serial.println("================================");
    }
}