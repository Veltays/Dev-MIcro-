#include <Arduino.h>
#include <avr/interrupt.h>

#define SetBit(x, y) ((x) |= (1 << (y)))
#define ClrBit(x, y) ((x) &= ~(1 << (y)))
#define TestBit(x, y) ((x) & (1 << (y)))

#define LED_PIN 13
#define BUTTON_PIN 2

volatile bool ledState = false;
volatile uint8_t interruptCount = 0;

// Macro
ISR(INT4_vect)
{
    ledState = !ledState;
    interruptCount++;
}

void setup()
{
    Serial.begin(115200);

    // instantiation de mon bouton
    // * DDRE est le registre de direction du port E
    // * PE4 est le bit correspondant au bouton sur le port E dans la datasheet ici on le met a en sortie
    ClrBit(DDRE, PE4); //! xxx0 xxxx


    // * PORTE est le registre de sortie du port E il permet de mettre le bouton en pull-up interne et d'éviter d'avoir une sortie flottante
    SetBit(PORTE, PE4); //! xxx1 xxxx

    // instantiation de ma led
    // * DDRB est le registre de direction du port B
    // * PB7 est le bit correspondant à la led sur le port B dans la datas
    SetBit(DDRB, PB7); //! 1xxx xxxx

    // Configuration de l'interruption pour le bouton
    //* Active le mode falling qui correspond a 10 pour ses 2 bits respectif dans EICRB
    //! 00 00 10 00
    SetBit(EICRB, ISC41);
    ClrBit(EICRB, ISC40);

    //* Active l'interuption du registre INT4 du bytes EIMSK
    //! 0000 1000
    SetBit(EIMSK, INT4); // Active l'interruption INT4

    //
    sei();

    Serial.println("System ready");
}

void loop()
{
    if (ledState)
        SetBit(PORTB, PB7);
    else
        ClrBit(PORTB, PB7);

    Serial.print("Bouton : ");
    Serial.print(TestBit(PINE, PE4) ? 1 : 0);

    Serial.print(" | LED : ");
    Serial.print(ledState);

    Serial.print(" | Interruptions : ");
    Serial.println(interruptCount);

    delay(200);
}