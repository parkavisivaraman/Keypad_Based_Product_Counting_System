#include "header.h"
unsigned char keyscan(void);
#define c0 ((IOPIN1 >> 23) & 1)
#define c1 ((IOPIN1 >> 24) & 1)
#define c2 ((IOPIN1 >> 25) & 1)
#define c3 ((IOPIN1 >> 26) & 1)
#define r0 (1 << 27)
#define r1 (1 << 28)
#define r2 (1 << 29)
#define r3 (1 << 30)

unsigned char key_lut[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};
unsigned char keyscan(void)
{
    unsigned char row_val, col_val;
   	IODIR1|= r0 | r1 | r2 | r3; // Set direction of row as o/p
    while(1) // inner while start
    {
        IOCLR1 = r0 | r1 | r2 | r3;
        IOSET1 = c0 | c1 | c2 | c3;
        while ((c0 & c1 & c2 & c3) == 1); // waiting for key press
       
        // testing for row 0
        IOCLR1 = r0;
        IOSET1 = r1 | r2 | r3;
        if ((c0 & c1 & c2 & c3) == 0)
        {
            row_val = 0;
            break;
        }
       
        // testing for row 1
        IOCLR1 = r1;
        IOSET1 = r0 | r2 | r3;
        if ((c0 & c1 & c2 & c3) == 0)
        {
            row_val = 1;
            break;
        }
       
        // testing for row 2
        IOCLR1 = r2;
        IOSET1 = r0 | r1 | r3;
        if ((c0 & c1 & c2 & c3) == 0)
        {
            row_val = 2;
            break;
        }
       
        // testing for row 3
        IOCLR1 = r3;
        IOSET1 = r0 | r1 | r2;
        if ((c0 & c1 & c2 & c3) == 0)
        {
            row_val = 3;
            break;
        }
    } // inner while end

    if (c0 == 0)
        col_val = 0;
    else if (c1 == 0)
        col_val = 1;
    else if (c2 == 0)
        col_val = 2;
    else
        col_val = 3;

    delay_milliseconds(250); // To avoid switch bouncing
    while ((c0 & c1 & c2 & c3) == 0); // waiting for key release
    return key_lut[row_val][col_val];
}