#include "header.h"

#define LED1 (1 << 17) /* P0.17 LED1 (belt running) */
#define LED2 (1 << 18) /* P0.18 LED2 (batch complete) */
#define BUZ (1 << 19) /* P0.19 buzzer */

extern volatile unsigned int count, product_detected;

int main(void)
{
    unsigned int num[2], value, n, i, started, fault, last;
    unsigned char key;

    LCD_INIT();
    motor_init();
    ir_init();

    IODIR0 |= LED1 | LED2 | BUZ;
    IOCLR0 = LED1 | LED2 | BUZ;

    T1PR = 14999; /* Timer1: 1 ms tick at PCLK = 15 MHz */
    T1TCR = 1;

    LCD_COMMAND(0x80); /* row 1 */
    LCD_STRING("KEYPAD BASED");
    LCD_COMMAND(0xC0); /* row 2 */
    LCD_STRING("PRODUCT COUNTING");
    delay_seconds(2);

    while(1)
    {
        /* num[0] = batch number, num[1] = quantity */
        for(i = 0; i < 2; i++)
        {
            value = 0;
            n = 0;

            LCD_COMMAND(0x01);
            LCD_COMMAND(0x80);
            if(i == 0)
                LCD_STRING("ENTER BATCH NO:");
            else
                LCD_STRING("ENTER QUANTITY:");

            while(1)
            {
                key = keyscan();

                if(key >= '0' && key <= '9' && n < 2)
                {
                    value = value * 10 + key - '0';
                    n++;
                    LCD_COMMAND(0xC0);
                    LCD_INTEGER(value);
                }
                else if(key == 'B') /* clear */
                {
                    value = 0;
                    n = 0;
                    LCD_COMMAND(0xC0);
                    LCD_STRING(" ");
                }
                else if(key == 'A' && value > 0) /* enter */
                    break;
            }

            num[i] = value;
        }

        count = 0;
        product_detected = 0;
        started = 0;
        fault = 0;
        last = 99;

        motor_forward();
        IOSET0 = LED1;

        LCD_COMMAND(0x01);
        LCD_COMMAND(0x80);
        LCD_STRING("BATCH:");
        LCD_INTEGER(num[0]);
        LCD_STRING(" QTY:");
        LCD_INTEGER(num[1]);
        LCD_COMMAND(0xC0);
        LCD_STRING("COUNT:");
        EXTINT = 0X03;


        while(count < num[1]) /* stops when count reaches quantity */
        {
            if(product_detected && !started)
            {
               T1TC = 0; started = 1;
            }
            if(!product_detected)
                   started = 0;

            if(started && T1TC >= 3000)
            {
                      fault = 1;
                      break;
            }

            if(count != last)
            {
                last = count;
                LCD_COMMAND(0xC6); /* row 2, column 7 */
                LCD_INTEGER(count);
            }
        }

        motor_stop();
        IOCLR0 = LED1;

        LCD_COMMAND(0x01);
        LCD_COMMAND(0x80);

        if(fault)
        {
            LCD_STRING("BELT FAULT");
            IOSET0 = BUZ;
            while(keyscan() != 'D'); /* press D to reset */
            IOCLR0 = BUZ;
        }
        else
        {
            LCD_STRING("BATCH COMPLETE");
            LCD_COMMAND(0xC0);
            LCD_STRING("TOTAL:");
            LCD_INTEGER(count);
            IOSET0 = LED2 | BUZ;
            delay_milliseconds(1000);
            IOCLR0 = BUZ;
            delay_seconds(2);
            IOCLR0 = LED2;
        }
    }
}