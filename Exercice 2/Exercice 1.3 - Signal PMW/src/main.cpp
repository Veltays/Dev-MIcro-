#include <Arduino.h>

#define PIN_PWM 11

uint8_t convert_to_8bits(uint8_t percent)
{
    return (percent * 255) / 100;
}

void setup()
{
    pinMode(PIN_PWM, OUTPUT); // Configure the pin as output
}

void loop()
{
    for (uint8_t percent = 0; percent <= 100; percent += 10)
    {
        analogWrite(PIN_PWM, convert_to_8bits(percent));
        delay(100);
    }
}