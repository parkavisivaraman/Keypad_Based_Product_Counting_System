#include "header.h"

volatile unsigned int product_detected = 0;
volatile unsigned int count = 0;

void EXT_INT0_isr(void) __irq
{
    product_detected = 1;

    EXTINT = (1 << 0);       // Clear EINT0 flag
    VICVectAddr = 0;         // Acknowledge interrupt
}

void EXT_INT1_isr(void) __irq
{
    if(product_detected == 1)
    {
        count++;
        product_detected = 1;
    }

    EXTINT = (1 << 1);       // Clear EINT1 flag
    VICVectAddr = 0;         // Acknowledge interrupt
}

void ir_init(void)
{
    // Configure P0.16 for EINT0 and P0.14 for EINT1 without touching other pins
    PINSEL1|= (1 << 0);  // P0.16 = EINT0
    PINSEL0|= (2 << 28); // P0.14 = EINT1

    // Set edge-triggered mode (falling edge)
    EXTMODE  = 0x03;
    EXTPOLAR = 0x00;

    // Clear any old pending flags
    EXTINT   = 0x03;

    // Setup Vector Interrupt Controller (VIC)
    VICVectAddr0 = (unsigned long)EXT_INT0_isr;
    VICVectCntl0 = 0x20 | 14;   // Channel 14 for EINT0

    VICVectAddr1 = (unsigned long)EXT_INT1_isr;
    VICVectCntl1 = 0x20 | 15;   // Channel 15 for EINT1

    // Enable both interrupts
    VICIntEnable = (1 << 14) | (1 << 15);
}