# Programming and Embedded Systems Portfolio

A collection of Python programming, data analysis, and embedded C projects developed for coursework and practical exercises.

## Projects

### 1. Python Fundamentals and Problem Solving
**File:** `E115 CA1 (25045501).ipynb`

A Jupyter Notebook demonstrating Python fundamentals through practical programming exercises, including variables, user input, string manipulation, conditional statements, loops, lists, dictionaries, input validation, Singapore postal-code lookup, and film-rating calculations.

**Technologies:** Python, Jupyter Notebook

### 2. Fitness Activity Data Analysis
**File:** `E115 CA2 Team 2.ipynb`

A data analysis project exploring a 502-record fitness activity dataset. The notebook uses data manipulation and visualisation techniques to inspect, filter, sort, clean, merge, and group records, then compare activity patterns using charts.

**Technologies:** Python, Pandas, Matplotlib, Jupyter Notebook

### 3. PIC18F4520 Microcontroller Programs
**Files:** `CA1.c`, `CA1_7Segment.c`, `CA1_Q7.c`

A set of embedded C exercises for the PIC18F4520 microcontroller:
- LCD message sequencing and LED control using Timer0.
- Four-digit seven-segment display multiplexing, with Timer0-triggered updates.
- Simultaneous counting on common-anode and common-cathode seven-segment displays.

**Technologies:** C, PIC18F4520, MPLAB X IDE, XC8

> The PIC18F4520 source files include references to project support headers such as `config.h` and `lcd.h`. Those dependencies are not included in this repository yet.

### 4. Ultrasonic Distance Sensor and LED Indicator
**File:** `hal_entry.c`

An embedded C application for a Renesas RA microcontroller that reads an ultrasonic sensor's echo pulse, estimates distance, and changes an LED blinking pattern based on the measured distance.

**Technologies:** C, Renesas Flexible Software Package (FSP), ultrasonic distance sensor

## Repository Structure

The files are currently kept together in one repository. They are being organised into separate project repositories so each project can have its own documentation and source files.

## Notes

These projects are learning and coursework exercises. Hardware-specific projects may require their original IDE configuration, board support package, libraries, and wiring setup to build and run.
