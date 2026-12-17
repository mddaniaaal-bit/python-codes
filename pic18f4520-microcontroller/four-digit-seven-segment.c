#include <xc.h>
#include "config.h"
#include <stdlib.h>

volatile unsigned char updateFlag = 0;

// First display value at power-up: 0253
volatile unsigned char digit[4] = {0, 2, 5, 3};

// Required first three display sets, in order:
// Power-up: 0253
// First Timer0 interrupt: 4027
// Second Timer0 interrupt: 7755
const unsigned char firstSets[3][4] = {
    {0, 2, 5, 3},
    {4, 0, 2, 7},
    {7, 7, 5, 5}
};

unsigned char setIndex = 1;  // 0253 is already displayed at startup

// Common-cathode seven-segment lookup table
const unsigned char segTable[10] = {
    0b00111111,  // 0
    0b00000110,  // 1
    0b01011011,  // 2
    0b01001111,  // 3
    0b01100110,  // 4
    0b01101101,  // 5
    0b01111101,  // 6
    0b00000111,  // 7
    0b01111111,  // 8
    0b01101111   // 9
};

// Timer0 low-priority interrupt.
// Fosc = 8 MHz, Fosc/4 = 2 MHz.
// Prescaler = 1:64, preload = 0x0BDC.
// 62,500 counts x 32 us = 2 seconds (nominal).
void __interrupt(low_priority) lowISR(void)
{
    if (INTCONbits.TMR0IE && INTCONbits.TMR0IF)
    {
        // Reload Timer0 for the next interval
        TMR0H = 0x0B;
        TMR0L = 0xDC;

        INTCONbits.TMR0IF = 0;
        updateFlag = 1;
    }
}

// Display the next required set of digits.
// After the three specified sets, generate pseudo-random digits.
void newDigits(void)
{
    unsigned char i;

    if (setIndex < 3)
    {
        for (i = 0; i < 4; i++)
        {
            digit[i] = firstSets[setIndex][i];
        }

        setIndex++;
    }
    else
    {
        for (i = 0; i < 4; i++)
        {
            digit[i] = (unsigned char)(rand() % 10);
        }
    }
}

// Multiplex the four seven-segment displays
void showDigits(void)
{
    unsigned char i;

    for (i = 0; i < 4; i++)
    {
        // Turn OFF all displays before changing segments
        LATA &= 0b11000011;

        // Output the segment pattern
        LATD = segTable[digit[i]];

        // Enable one display at a time: RA2, RA3, RA4, RA5
        LATA |= (unsigned char)(0b00000100 << i);

        __delay_ms(2);
    }

    // Turn OFF all displays after the refresh scan
    LATA &= 0b11000011;
}

void main(void)
{
    ADCON1 = 0x0F;
    CMCON = 0x07;

    TRISD = 0x00;
    TRISA = 0b11000011;

    LATD = 0x00;
    LATA = 0x00;

    // Seed the pseudo-random generator.
    // This makes the random sequence repeat between power-ups.
    srand(1234);

    // Configure Timer0:
    // 16-bit mode, internal clock Fosc/4, prescaler 1:64.
    // Timer0 remains OFF during setup.
    T0CON = 0b00000101;

    // Load Timer0 preload for approximately 2 seconds
    TMR0H = 0x0B;
    TMR0L = 0xDC;

    // Enable interrupt priorities and set Timer0 to low priority
    RCONbits.IPEN = 1;
    INTCON2bits.TMR0IP = 0;

    INTCONbits.TMR0IF = 0;
    INTCONbits.TMR0IE = 1;

    INTCONbits.GIEH = 1;
    INTCONbits.GIEL = 1;

    // Start Timer0
    T0CONbits.TMR0ON = 1;

    while (1)
    {
        if (updateFlag)
        {
            updateFlag = 0;
            newDigits();
        }

        // Continuously refresh the display
        showDigits();
    }
}
