# ES_Course_Labs - PIC Embedded Systems Drivers

Embedded systems lab work for the PIC16F877A, written in MikroC PRO. I built
this as a set of bare-metal peripheral drivers organised into a layered
architecture (MCAL / HAL / APP), within a structure provided for the course.

The drivers are register-level - they write directly to the PIC's registers
rather than using ready-made libraries, which is the part I wanted to learn.

## Layers

- MCAL (Microcontroller Abstraction Layer) - the low-level drivers that talk
  directly to hardware registers:
    - GPIO - pin direction, read, write
    - USART - serial TX/RX with interrupt + callback
    - EXT_INT - external interrupt with edge select and callback
    - TIMER_0 - Timer0 with prescaler, preload, and overflow callback
    - INTERRUPT_MANAGER - central interrupt routing
- HAL (Hardware Abstraction Layer) - higher-level components built on the MCAL:
    - LED - on / off / toggle built on GPIO
- APP - the application / test layer that uses the drivers:
    - main.c - a Bluetooth-controlled motor + LED demo over USART
    - timer_test.c - a Timer0 test that blinks an LED from the timer overflow
      interrupt
- SERVICES - shared helpers (STD_TYPES, BIT_MATH)

## Driver design

Each MCAL driver follows the same four-file pattern:

- _Interface.h - the public functions and config defines (what you call)
- _Private.h   - register addresses (hardware details)
- _Config.h    - configurable defaults
- .c           - the implementation

Interrupt-driven drivers (USART, EXT_INT, TIMER_0) use a callback pattern: you
register a function with SetCallback, and the driver calls it from its ISR. The
INTERRUPT_MANAGER checks which interrupt flag fired and routes to the right ISR.

## Notes

- Built and simulated for the PIC16F877A in MikroC PRO.
- Only one main() can be active in a MikroC build, so the APP layer has two
  separate test programs (main.c and timer_test.c) - include one at a time
  depending on what you're testing.
- The structured layout was provided for the course; I implemented the drivers.
