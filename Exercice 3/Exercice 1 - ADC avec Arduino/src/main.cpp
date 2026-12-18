#include <Arduino.h>

#define PIN_ADC A0
#define DELAY_SECOND 1000

uint32_t lastMillis = 0;

void setup()
{
    Serial.begin(115200);
    analogReference(DEFAULT);
}

void loop()
{
    if (millis() - lastMillis >= DELAY_SECOND)
    {
        lastMillis = millis();

        uint16_t value = analogRead(PIN_ADC);

        Serial.print("Analog value: ");
        Serial.println(value);
    }
}