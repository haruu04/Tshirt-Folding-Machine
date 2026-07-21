# Automated T-Shirt Folding Machine

Firmware for a pneumatic t-shirt folding machine built around a **PIC16F877A**.
Place a shirt on the flaps, press the button, and three pneumatic cylinders fold
it automatically.

This is the microcontroller code for the project *"Design and Fabrication of
Automated T-Shirt Folding Machine"* (Department of Mechatronics Engineering, Sri
Krishna College of Engineering and Technology).

## How it works

An IR sensor confirms a shirt is on the folding flaps, and a push button starts
the cycle. The machine then folds in the order **B → A → C**, driving each
pneumatic cylinder through a relay and a 5/2 solenoid valve:

1. **Cylinder B** extends — folds the first side flap, holds, then retracts.
2. **Cylinder A** extends — folds the other side flap, holds, then retracts.
3. **Cylinder C** extends — folds bottom-to-top to complete the shirt, retracts.

A status LED stays lit while a cycle is running. Each cylinder's extend time
(`FOLD_TIME_MS`) and the pause between folds (`GAP_TIME_MS`) are set at the top
of `main.c` and can be tuned to the cylinders and air pressure.

## Pin map (PIC16F877A)

| Signal | Pin | Direction | Connects to |
|--------|-----|-----------|-------------|
| IR sensor (shirt detect) | RB0 | input | IR module output (active-low) |
| Start button | RB1 | input | button to GND (internal pull-up) |
| Relay A | RD0 | output | solenoid valve → cylinder A |
| Relay B | RD1 | output | solenoid valve → cylinder B |
| Relay C | RD2 | output | solenoid valve → cylinder C |
| Status LED | RD3 | output | indicator LED |

Clock: external **20 MHz** crystal (HS oscillator) on OSC1/OSC2.

## Notes on polarity

- The IR sensor and button are read **active-low** (0 = shirt present / pressed),
  using the PIC's internal PORTB pull-ups.
- The relays default to **active-high** (`RELAY_ON = 1`). If your relay board
  energises on a LOW signal, just swap `RELAY_ON` / `RELAY_OFF` in `main.c`.

## Build & flash

1. Open the project in **MPLAB X IDE** with the **XC8** compiler; target
   **PIC16F877A**.
2. Add `main.c` to the project and build.
3. Flash the resulting `.hex` with a **PICkit** (or similar) programmer.

## Safety

Cylinders move under air pressure. Keep hands clear of the flaps during a cycle,
and make sure all three cylinders are retracted (the power-on state) before
loading a shirt.
