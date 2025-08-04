# AVR LED Timer Project

This project is written in C for AVR microcontrollers and demonstrates how to use **Timers 1 and 3** to drive LED behavior with precise timing. The code sets up interrupt-driven timing mechanisms to allow patterns such as **SOS signaling**, **pulse glow effects**, and **light shows**.

## Features

- **Timer1**: Fires every 1 microsecond for high-resolution timing.
- **Timer3**: Fires every 10 milliseconds for slower updates.
- **Interrupt Service Routines (ISRs)** to increment counters used for scheduling LED events.
- Placeholder functions for:
  - `led_state(uint8_t LED, uint8_t state)`
  - `glow(uint8_t LED, float brightness)`
  - `pulse_glow(uint8_t LED)`
  - `light_show()`
- `SOS()` function demonstrates how to build Morse code signals using LED patterns.

## Getting Started

### Requirements

- AVR microcontroller (e.g., ATmega328P, ATmega2560)
- AVR-GCC toolchain
- Makefile or build environment to compile C code for AVR
- ISP Programmer or Arduino-as-ISP
- LEDs connected to GPIO pins

### Compilation

Make sure `avr-gcc` and `avrdude` are installed. You can compile using:

```bash
avr-gcc -DF_CPU=16000000UL -mmcu=atmega328p -Os -o led_timer.elf led_timer.c
avr-objcopy -O ihex led_timer.elf led_timer.hex
```

Upload using:

```bash
avrdude -c usbtiny -p m328p -U flash:w:led_timer.hex
```

(Change the programmer and MCU name depending on your hardware.)

## Code Structure

- **Timers Setup**: Uses CTC (Clear Timer on Compare Match) mode for both timers.
- **Interrupts**: `TIMER1_COMPA_vect` and `TIMER3_COMPA_vect` increase global counters for scheduling.
- **Morse Code (SOS)**: The `SOS()` function contains a predefined pattern and timing array to blink out "SOS" using LEDs.

## Usage

Uncomment any of the following in `main()` to test:

```c
SOS();
glow(2, 0.01);
pulse_glow(3);
light_show();
```

You can also directly control LEDs:

```c
led_state(0, 1);
_delay_ms(1000);
led_state(0, 0);
```


