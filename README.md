# Keypad-Based Product Counting and Automatic Batch Packing System

## Project Overview

This project implements an automatic product counting and batch control system using the LPC2129 ARM7 microcontroller.

The system allows users to enter the required batch quantity through a 4×4 keypad. A conveyor belt driven by a DC motor transports the products, while two IR sensors detect and verify product movement.

The first IR sensor detects products entering the conveyor, and the second IR sensor confirms their arrival at the packing station. External interrupts are used for product detection, while Timer0 monitors product arrival time to identify missing-product faults.

Once the required batch quantity is reached, the conveyor motor automatically stops, and the LCD displays the batch completion status.

## Objectives

- Automate product counting on a conveyor belt.
- Allow users to enter batch quantities through a keypad.
- Detect and verify products using two IR sensors.
- Implement interrupt-based product detection.
- Detect product arrival timeout faults using Timer0.
- Automatically stop the conveyor when the target quantity is reached.

## Hardware Components

- LPC2129 ARM7 Microcontroller
- 16×4 Alphanumeric LCD
- 4×4 Matrix Keypad
- Two IR Sensor Modules
- L293D Motor Driver IC
- DC Geared Motor
- Buzzer
- Red and Green LEDs
- Power Supply

## Software and Technologies

- Embedded C
- Keil µVision IDE
- Proteus Design Suite
- Flash Magic

## Working Principle

1. The system initializes the LCD, keypad, motor and IR sensors.
2. The user enters the required batch quantity using the keypad.
3. Pressing the START key activates the conveyor motor.
4. IR Sensor 1 detects incoming products.
5. IR Sensor 2 verifies product arrival at the packing station.
6. External interrupts handle product detection events.
7. Timer0 monitors the product arrival timeout.
8. If a product fails to reach the second sensor within the specified time, the system identifies a product-missing fault.
9. When the required count is reached, the motor stops automatically and the LCD displays BATCH COMPLETE.

## Embedded Concepts Implemented

- GPIO Interfacing
- LCD Interfacing
- Matrix Keypad Scanning
- External Interrupts (EINT0 and EINT1)
- Interrupt Service Routines (ISR)
- Timer0 Configuration
- DC Motor Control
- Fault Detection



## Author

Parkavi

## License

This project is intended for educational and learning purposes.
