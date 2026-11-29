#ifndef DELAY_H
#define DELAY_H
#include "header.h"
void delay_seconds(unsigned int sec)
{
T0PR=15000000-1;
T0TCR=0X01;
while(T0TC<sec);
T0TCR|=(1<<1);
T0TCR=0X00;
}
void delay_milliseconds(unsigned int ms)
{
T0PR=15000-1;
T0TCR=0X01;
while(T0TC<ms);
T0TCR=(1<<1);
T0TCR=0X00;
}
#endif