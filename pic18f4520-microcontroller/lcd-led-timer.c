#include <xc.h>
#include "config.h"
#include "lcd.h"

/* Prescaler 1:256 -> tick = 128 us
 * 3 s / 128 us = 23438 ticks
 * Initial value = 65536 - 23438 = 42098 = 0xA472
 */
#define TMR0_H  0xA4
#define TMR0_L  0x72

/* Every message is padded to 16 characters so it fully overwrites the previous one */
const char *msg[3] = {
    "Beautiful Day!  ",
    "Microcontroller!",
    "Love it!        "
};

volatile unsigned char msgIndex = 1;   /* message 0 is shown in main, so next is 1 */

void __interrupt() isr(void)
{
    if (TMR0IE && TMR0IF)
    {
        TMR0H = TMR0_H;                  /* high byte first */
        TMR0L = TMR0_L;
        INTCONbits.TMR0IF = 0;

        unsigned char saved = LATD;      /* save LED state */

        LCD_GoTo(1, 0);
        LCD_WriteString((char *)msg[msgIndex]);

        LATD = saved;                    /* restore LED state */

        msgIndex++;
        if (msgIndex >= 3)
            msgIndex = 0;
    }
}

void main(void)
{
    /* LCD setup */
    LCD_Initialize();
    LCD_WriteCommand(0x0C);              /* display ON, cursor OFF */

    LCD_GoTo(0, 0);
    LCD_WriteString("TIMER INTERRUPT:");
    LCD_GoTo(1, 0);
    LCD_WriteString((char *)msg[0]);     /* first message shown immediately */

    /* LEDs */
    TRISD = 0x00;
    LATD  = 0x00;

    /* TIMER0: 16-bit, internal clock, prescaler 1:256, stopped */
    T0CON = 0x07;
    TMR0H = TMR0_H;
    TMR0L = TMR0_L;

    RCONbits.IPEN     = 0;               /* no priority levels */
    INTCONbits.TMR0IF = 0;
    INTCONbits.TMR0IE = 1;
    INTCONbits.GIE    = 1;
    T0CONbits.TMR0ON  = 1;               /* start timer: T0CON = 0x87 */

    while (1)
    {
        LATD = 0xFF;
        __delay_ms(3000);
        LATD = 0x00;
        __delay_ms(3000);
    }
}