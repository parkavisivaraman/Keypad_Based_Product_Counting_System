
#include "header.h"

#define IN1 (1 << 10)
#define IN2 (1 << 11)

void motor_init(void)
{
    IODIR0 |= IN1 | IN2;

    IOCLR0 = IN1 | IN2;
}

void motor_forward(void)
{
    IOSET0 = IN1;
    IOCLR0 = IN2;
}

void motor_stop(void)
{
    IOCLR0 = IN1 | IN2;
}
