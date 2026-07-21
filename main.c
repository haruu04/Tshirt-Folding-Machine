/*
 * Automated T-Shirt Folding Machine - PIC16F877A firmware
 * -------------------------------------------------------
 * Folds a t-shirt with three pneumatic cylinders (A, B, C) driven through
 * relays / 5-2 solenoid valves. An IR sensor confirms a shirt is on the flaps
 * and a push button starts the cycle. The folding order is B -> A -> C:
 *
 *      1. Cylinder B extends  -> side flap folds, holds, then retracts
 *      2. Cylinder A extends  -> other side flap folds, holds, then retracts
 *      3. Cylinder C extends  -> bottom-to-top fold completes the shirt, retracts
 *
 * Build:  MPLAB X IDE + XC8 compiler, target PIC16F877A, 20 MHz crystal (HS).
 * Based on: "Design and Fabrication of Automated T-Shirt Folding Machine",
 *           Dept. of Mechatronics, Sri Krishna College of Engineering & Tech.
 */

#define _XTAL_FREQ 20000000UL          /* 20 MHz crystal - used by __delay_ms() */

/* ---- PIC16F877A configuration bits ---- */
#pragma config FOSC  = HS              /* HS oscillator (external 20 MHz crystal) */
#pragma config WDTE  = OFF             /* Watchdog Timer off                      */
#pragma config PWRTE = ON              /* Power-up Timer on                       */
#pragma config BOREN = ON              /* Brown-out Reset on                      */
#pragma config LVP   = OFF             /* Low-voltage programming off (RB3 = I/O) */
#pragma config CPD   = OFF             /* Data EEPROM protection off              */
#pragma config WRT   = OFF             /* Flash write protection off              */
#pragma config CP    = OFF             /* Flash code protection off               */

#include <xc.h>

/* ========================= USER CONFIGURATION ========================= */
/* Inputs */
#define IR_SENSOR    PORTBbits.RB0     /* IR garment sensor  (active-low: 0 = shirt present) */
#define START_BTN    PORTBbits.RB1     /* start push button  (active-low: 0 = pressed)       */

/* Outputs (relay -> solenoid valve -> pneumatic cylinder) */
#define RELAY_A      PORTDbits.RD0     /* cylinder A */
#define RELAY_B      PORTDbits.RD1     /* cylinder B */
#define RELAY_C      PORTDbits.RD2     /* cylinder C */
#define STATUS_LED   PORTDbits.RD3     /* lit while a fold cycle is running */

/* Logic levels - flip these two if your relay board is active-low */
#define RELAY_ON     1
#define RELAY_OFF    0

/* Read helpers (both inputs are active-low with PORTB pull-ups) */
#define SHIRT_PRESENT()   (IR_SENSOR == 0)
#define BUTTON_PRESSED()  (START_BTN == 0)

/* Timing (milliseconds) - tune to your cylinders / air pressure */
#define FOLD_TIME_MS   1500            /* how long each cylinder stays extended */
#define GAP_TIME_MS     500            /* pause between consecutive folds        */
#define DEBOUNCE_MS      30
/* ===================================================================== */

/* __delay_ms() has a small maximum argument, so loop it for long delays. */
static void delay_ms(unsigned int ms)
{
    while (ms--) {
        __delay_ms(1);
    }
}

/* Run one full fold: B, then A, then C - each extend, hold, retract. */
static void fold_cycle(void)
{
    STATUS_LED = 1;                    /* indicate cycle running */

    RELAY_B = RELAY_ON;  delay_ms(FOLD_TIME_MS);  RELAY_B = RELAY_OFF;  delay_ms(GAP_TIME_MS);
    RELAY_A = RELAY_ON;  delay_ms(FOLD_TIME_MS);  RELAY_A = RELAY_OFF;  delay_ms(GAP_TIME_MS);
    RELAY_C = RELAY_ON;  delay_ms(FOLD_TIME_MS);  RELAY_C = RELAY_OFF;  delay_ms(GAP_TIME_MS);

    STATUS_LED = 0;                    /* cycle complete */
}

void main(void)
{
    /* Port directions */
    TRISBbits.TRISB0 = 1;              /* IR sensor  -> input */
    TRISBbits.TRISB1 = 1;              /* start btn  -> input */
    TRISD = 0x00;                      /* PORTD (relays + LED) -> outputs */

    /* Enable PORTB internal pull-ups (for the sensor and button). */
    OPTION_REG &= 0x7F;                /* clear nRBPU (bit 7) */

    /* Safe initial state: all cylinders retracted, LED off. */
    PORTD = 0x00;
    RELAY_A = RELAY_OFF;
    RELAY_B = RELAY_OFF;
    RELAY_C = RELAY_OFF;
    STATUS_LED = 0;

    while (1) {
        /* Start only on a debounced button press with a shirt on the flaps. */
        if (BUTTON_PRESSED()) {
            delay_ms(DEBOUNCE_MS);
            if (BUTTON_PRESSED() && SHIRT_PRESENT()) {
                fold_cycle();
                while (BUTTON_PRESSED()) {  /* wait for release, avoids re-trigger */
                    continue;
                }
            }
        }
    }
}
