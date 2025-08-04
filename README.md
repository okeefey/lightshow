# AVR Light Show Project

**Author:** Owen O'Keefe  
**Filename:** `lightshow.c`  
**Platform:** AVR Microcontroller (e.g., ATmega2560)  
**Clock:** 16 MHz

## Description

This AVR C project uses Timer1 and Timer3 to drive a variety of LED behaviors including:

- Morse code for **SOS**
- Pulse-width modulation (PWM) for glowing effects
- A dynamic **light show** with patterns and animations

Timers are configured with interrupts to maintain precise timekeeping, and the LED states are controlled through direct manipulation of PORTL.

---

## Features

- **Timer1**: Fires every 1 microsecond
- **Timer3**: Fires every 10 milliseconds
- **Interrupt Service Routines (ISRs)** increment global counters for scheduling LED events
- **Functions:**
  - `led_state()` — Controls individual LEDs on PORTL
  - `SOS()` — Blinks an SOS Morse pattern
  - `glow()` — Fades an LED based on brightness level using PWM
  - `pulse_glow()` — Cycles LED brightness up and down smoothly
  - `light_show()` — A timed sequence of animated LED patterns

---

## Getting Started

### Requirements

- AVR-compatible board (e.g., Arduino Mega using ATmega2560)
- AVR-GCC compiler toolchain
- AVR programmer (e.g., USBasp or Arduino-as-ISP)
- LEDs connected to PORTL pins

### Building and Flashing

```bash
avr-gcc -DF_CPU=16000000UL -mmcu=atmega2560 -Os -o lightshow.elf lightshow.c
avr-objcopy -O ihex lightshow.elf lightshow.hex
avrdude -c usbtiny -p m2560 -U flash:w:lightshow.hex
```

Update `-mmcu` and `-c` based on your actual microcontroller and programmer.

---

## Usage

Uncomment the desired function calls in `main()`:

```c
SOS();
glow(2, 0.01);
pulse_glow(3);
light_show();
```

Each function demonstrates a different behavior pattern using the timer interrupts and LED control system.

---

## LED Configuration (PORTL)

Each bit in `PORTL` controls one LED:

| LED Index | PORTL Bit |
|-----------|-----------|
| 0         | PL7       |
| 1         | PL5       |
| 2         | PL3       |
| 3         | PL1       |
| 4         | PL4       |
| 5         | PL2       |
| 6         | PL1       |
| 7         | PL0       |

*Note: Some bit overlaps exist — ensure physical wiring matches your desired behavior.*

---

## Notes

- Timer precision and prescaler values are calibrated based on a 16 MHz clock.
- Avoid enabling multiple LED effects simultaneously as they share timing resources.
