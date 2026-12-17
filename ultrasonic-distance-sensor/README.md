# Ultrasonic Distance Sensor

This project is an embedded C application for a Renesas RA microcontroller board. It uses an ultrasonic sensor's trigger and echo signals to estimate distance, then changes the blink rate of the board's LED according to the measured distance.

## Hardware Pin Assignments

| Function | RA board pin |
|---|---|
| Trigger (TRIG) | P100 |
| Echo (ECHO) | P101 |
| LED3 | P003 |

The pin assignments are defined at the top of `ultrasonic-distance-sensor.c`.

## How It Works

1. The program sends a 10-microsecond trigger pulse to the ultrasonic sensor.
2. It waits for the echo input to go HIGH and measures the echo pulse duration in software.
3. It estimates the distance from the measured pulse duration.
4. It changes the LED3 blink interval based on the calculated distance.

## LED Behaviour

| Calculated distance | LED blink interval |
|---|---|
| Less than 10 cm | 200 ms ON / 200 ms OFF |
| 10 cm to less than 20 cm | 500 ms ON / 500 ms OFF |
| 20 cm or more | 1 second ON / 1 second OFF |

## Development Environment

- Platform: Renesas RA microcontroller
- Framework: Renesas Flexible Software Package (FSP)
- Source file: `ultrasonic-distance-sensor.c`
- Header dependency: `hal_data.h`

## Setup Notes

- Create or open a Renesas RA project configured for the board and FSP version being used.
- Configure P100 and P101 for the sensor trigger and echo signals, and P003 for LED3, using the project's I/O configuration.
- Ensure the sensor's electrical levels are compatible with the microcontroller's GPIO pins. Use suitable level shifting where required.
- The source depends on the generated `hal_data.h` and the project's configured I/O port and delay modules. Those generated project files are not included in this repository folder.

## Important

This is a coursework/demo implementation. The source uses software polling loops to detect the echo pulse. For a more robust application, add timeout handling so the program cannot wait indefinitely if an echo is not received, and verify the distance conversion against the sensor and timing configuration used by the hardware.
