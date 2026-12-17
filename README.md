# Programming and Embedded Systems Portfolio

A collection of Python programming, data analysis, and embedded C projects developed through coursework and practical exercises.

## Projects

### 1. Python Fundamentals and Problem Solving
**Source:** [python-fundamentals.ipynb](python-fundamentals/python-fundamentals.ipynb)

A Jupyter Notebook demonstrating Python fundamentals through practical exercises, including variables, user input, string manipulation, conditional statements, loops, lists, dictionaries, input validation, postal-code lookup, and film-rating calculations.

**Technologies:** Python, Jupyter Notebook

### 2. Fitness Activity Data Analysis
**Source:** [fitness-activity-analysis.ipynb](fitness-activity-analysis/fitness-activity-analysis.ipynb)

A data analysis project exploring a 502-record fitness activity dataset. The notebook demonstrates data inspection, cleaning, filtering, sorting, merging, grouping, and visualisation of activity patterns.

**Technologies:** Python, Pandas, Matplotlib, Jupyter Notebook

### 3. PIC18F4520 Microcontroller Programs
**Source files:**
- [LCD message and LED timer](pic18f4520-microcontroller/lcd-led-timer.c)
- [Four-digit seven-segment display](pic18f4520-microcontroller/four-digit-seven-segment.c)
- [Dual seven-segment counter](pic18f4520-microcontroller/dual-seven-segment-counter.c)

A set of embedded C exercises covering LCD message sequencing, LED control, Timer0 interrupts, multiplexed four-digit displays, and common-anode/common-cathode seven-segment counters.

**Technologies:** C, PIC18F4520, MPLAB X IDE, XC8

### 4. Ultrasonic Distance Sensor and LED Indicator
**Source:** [ultrasonic-distance-sensor.c](ultrasonic-distance-sensor/ultrasonic-distance-sensor.c)

An embedded C application for a Renesas RA microcontroller. It measures an ultrasonic sensor's echo pulse, estimates distance, and changes an LED blinking pattern according to the measured distance.

**Technologies:** C, Renesas Flexible Software Package (FSP), ultrasonic distance sensor

## Notes

These are learning and coursework projects. Hardware-specific applications may require their original IDE configuration, support headers, board support packages, libraries, and wiring setup. The PIC18F4520 source files refer to support headers such as `config.h` and `lcd.h`, which are not included here.
