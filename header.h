
#ifndef HEADER_H
#define HEADER_H

#include <lpc21xx.h>

// LCD functions
void LCD_INIT(void);
void LCD_COMMAND(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STRING(unsigned char *);
void LCD_INTEGER(int n);
// Keypad function
unsigned char keyscan(void);

void delay_milliseconds(unsigned int );
void delay_seconds(unsigned int );

// Batch quantity function
unsigned int get_batch_qty(void);
// Motor Function
void motor_init(void);
void motor_forward(void);
void motor_stop(void);
// IR sensor functions and product count
void ir_init(void);
extern volatile unsigned int count;

#endif
