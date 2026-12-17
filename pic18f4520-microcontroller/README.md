# PIC18F4520 Microcontroller Projects

This folder contains three embedded C programs developed for the **PIC18F4520 microcontroller** using the MPLAB X IDE and the XC8 compiler.

## Projects

### 1. LCD Message and LED Timer
**File:** `lcd-led-timer.c`

- Displays a sequence of messages on a 16x2 LCD:
  - `Beautiful Day!`
  - `Microcontroller!`
  - `Love it!`
- Uses Timer0 to trigger an LCD message update at approximately 3-second intervals.
- Turns the LEDs connected to PORTD on and off with 3-second intervals.

**Dependencies:** This source includes `config.h` and `lcd.h`. Add the matching project support files and LCD library to your MPLAB X project before building.

### 2. Four-Digit Seven-Segment Display
**File:** `four-digit-seven-segment.c`

- Drives four multiplexed common-cathode seven-segment displays.
- Shows `0253` at startup, followed by `4027` and `7755`.
- Generates pseudo-random digits after the three specified display sets.
- Uses Timer0 to request a new number approximately every 2 seconds.
- Uses PORTD for segment data and RA2 to RA5 to select the four displays.

### 3. Dual Seven-Segment Counter
**File:** `dual-seven-segment-counter.c`

- Drives a common-anode display through PORTD and a common-cathode display through PORTC.
- The PORTD display counts upward from 0 to 9.
- The PORTC display counts downward from 9 to 0.
- Both displays update approximately every 2 seconds using Timer0.

## Development Environment

- Microcontroller: PIC18F4520
- IDE: MPLAB X IDE
- Compiler: Microchip XC8
- Timer: Timer0

## Notes

- The seven-segment programs use lookup tables for the segment patterns. Check the wiring and segment bit order against your circuit before running the programs.
- The timer intervals are based on the clock and prescaler assumptions documented in each source file. Actual timing depends on the configured oscillator and hardware.
- The LCD project requires the matching `config.h` and `lcd.h` files, which are not included in this folder.
