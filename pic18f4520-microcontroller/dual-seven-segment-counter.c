#include <xc.h>
#include "config.h"

// PORTD: Common-anode display (counts 0 to 9)
// PORTC: Common-cathode display (counts 9 to 0)

volatile unsigned char timer0Flag = 0;
unsigned char upDigit = 0;
unsigned char downDigit = 9;

// Common-anode segment patterns
// Bit order: RD/RC0=A, 1=B, 2=C, 3=D,
//            4=E, 5=F, 6=G, 7=DP
const unsigned char commonAnode[10] = {
    0x40,  // 0
    0x79,  // 1
    0x24,  // 2
    0x30,  // 3
    0x19,  // 4
    0x12,  // 5
    0x02,  // 6
    0x78,  // 7
    0x00,  // 8
    0x10   // 9
};

// Common-cathode segment patterns
const unsigned char commonCathode[10] = {
    0x3F,  // 0
    0x06,  // 1
    0x5B,  // 2
    0x4F,  // 3
    0x66,  // 4
    0x6D,  // 5
    0x7D,  // 6
    0x07,  // 7
    0x7F,  // 8
    0x6F   // 9
};

// Timer0 low-priority interrupt.
// Fosc = 8 MHz, instruction clock = Fosc/4 = 2 MHz.
// Prescaler = 1:64.
// Timer tick = 32 us.
// 62,500 ticks = 2 seconds.
// Preload = 65,536 - 62,500 = 3,036 = 0x0BDC.
void __interrupt(low_priority) lowISR(void)
{
    if (INTCONbits.TMR0IE && INTCONbits.TMR0IF)
    {
        TMR0H = 0x0B;
        TMR0L = 0xDC;

        INTCONbits.TMR0IF = 0;
        timer0Flag = 1;
    }
}

void main(void)
{
    // Configure PORTC and PORTD as digital outputs
    ADCON1 = 0x0F;
    CMCON = 0x07;

    TRISC = 0x00;
    TRISD = 0x00;

    LATC = 0x00;
    LATD = 0xFF;

    // Initial display: PORTD = 0, PORTC = 9
    LATD = commonAnode[upDigit];
    LATC = commonCathode[downDigit];

    // Configure Timer0:
    // 16-bit mode, internal clock Fosc/4, prescaler 1:64.
    // Timer0 remains OFF while configured.
    T0CON = 0b00000101;

    // Load Timer0 preload
    TMR0H = 0x0B;
    TMR0L = 0xDC;

    // Enable interrupt priorities; Timer0 uses low priority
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
        if (timer0Flag)
        {
            timer0Flag = 0;

            // PORTD counts upward: 0, 1, 2 ... 9, then 0
            if (upDigit >= 9)
                upDigit = 0;
            else
                upDigit++;

            // PORTC counts downward: 9, 8, 7 ... 0, then 9
            if (downDigit == 0)
                downDigit = 9;
            else
                downDigit--;

            // Update both displays
            LATD = commonAnode[upDigit];
            LATC = commonCathode[downDigit];
        }
    }
}
