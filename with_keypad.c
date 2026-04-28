#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

/*
 * 4x4 Keypad — all 8 pins on PORTD:
 *   Row 1 → PD0  (Pin 2)      Col 1 → PD4  (Pin 6)
 *   Row 2 → PD1  (Pin 3)      Col 2 → PD5  (Pin 11)
 *   Row 3 → PD2  (Pin 4)      Col 3 → PD6  (Pin 12)
 *   Row 4 → PD3  (Pin 5)      Col 4 → PD7  (Pin 13)
 *
 * Keypad layout:
 *   1  2  3  A
 *   4  5  6  B
 *   7  8  9  C   → press C to START auto-counting
 *   *  0  #  D   → press D to STOP
 *
 * 7-segment (common-anode, LOW = ON):
 *   A=PC3(Pin26) B=PC5(Pin28) C=PC2(Pin25)
 *   D=PB6(Pin9)  E=PC4(Pin27) F=PC0(Pin23) G=PC1(Pin24)
 *
 * Switch: pin 14 (PB0) → input with pull-up
 * LED:    pin 13 (PB1) → output, sinks to GND when switch pressed
 */

static const char keys[4][4] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

/* -------- 7-segment helpers -------- */
static void seg_off(void) {
    PORTC |= 0x3F;
    PORTB |= (1 << PB6);
}

static void show_digit(int d) {
    seg_off();
    switch(d) {
        case 0: PORTC &= ~((1<<PC3)|(1<<PC5)|(1<<PC2)|(1<<PC0)|(1<<PC4)); PORTB &= ~(1<<PB6); break;
        case 1: PORTC &= ~((1<<PC5)|(1<<PC2)); break;
        case 2: PORTC &= ~((1<<PC3)|(1<<PC5)|(1<<PC1)|(1<<PC4)); PORTB &= ~(1<<PB6); break;
        case 3: PORTC &= ~((1<<PC3)|(1<<PC5)|(1<<PC1)|(1<<PC2)); PORTB &= ~(1<<PB6); break;
        case 4: PORTC &= ~((1<<PC0)|(1<<PC1)|(1<<PC5)|(1<<PC2)); break;
        case 5: PORTC &= ~((1<<PC3)|(1<<PC0)|(1<<PC1)|(1<<PC2)); PORTB &= ~(1<<PB6); break;
        case 6: PORTC &= ~((1<<PC3)|(1<<PC0)|(1<<PC1)|(1<<PC4)|(1<<PC2)); PORTB &= ~(1<<PB6); break;
        case 7: PORTC &= ~((1<<PC3)|(1<<PC5)|(1<<PC2)); break;
        case 8: PORTC &= ~0x3F; PORTB &= ~(1<<PB6); break;
        case 9: PORTC &= ~((1<<PC3)|(1<<PC5)|(1<<PC2)|(1<<PC0)|(1<<PC1)); PORTB &= ~(1<<PB6); break;
    }
}

/* -------- Keypad scan (rows PD0-PD3, cols PD4-PD7) -------- */
static void rows_high(void) {
    PORTD |= 0x0F;        // PD0-PD3 HIGH
}

static void col_input_high(void) {
    DDRD  &= 0x0F;        // PD4-PD7 = INPUT
    PORTD |= 0xF0;        // PD4-PD7 pull-ups HIGH
}

static void drive_row_low(uint8_t r) {
    PORTD &= ~((1 << r) & 0x0F);  // pull one row LOW
}

static int8_t read_col(void) {
    _delay_us(10);
    if (!(PIND & (1 << PD4))) return 0;
    if (!(PIND & (1 << PD5))) return 1;
    if (!(PIND & (1 << PD6))) return 2;
    if (!(PIND & (1 << PD7))) return 3;
    return -1;
}

static uint8_t scan_key(void) {
    rows_high();
    col_input_high();

    for (uint8_t r = 0; r < 4; r++) {
        drive_row_low(r);
        int8_t c = read_col();
        if (c >= 0) {
            rows_high();
            _delay_ms(250);  // debounce
            return (uint8_t)keys[r][c];
        }
        PORTD |= (1 << r);  // restore row HIGH before next
    }
    rows_high();
    return 0;
}

int main(void) {
    /* ---- 7-segment outputs ---- */
    DDRC  |= 0x3F;
    DDRB  |= (1 << PB6);

    /* ---- Keypad: rows PD0-PD3 OUTPUT ---- */
    DDRD  |= 0x0F;
    rows_high();

    /* ---- Keypad: cols PD4-PD7 INPUT + pull-up ---- */
    col_input_high();

    /* ---- Switch (pin 14 = PB0) INPUT with pull-up ---- */
    DDRB  &= ~(1 << PB0);
    PORTB |=  (1 << PB0);

    /* ---- LED (pin 13 = PB1) OUTPUT ---- */
    DDRB  |=  (1 << PB1);
    PORTB &= ~(1 << PB1);  // start OFF

    seg_off();

    uint8_t counting = 0;

    for (;;) {
        /* ---- Switch → LED ---- */
        if (!(PINB & (1 << PB0))) {
            /* switch pressed (pulled to GND) → LED on */
            /* LED: one side to VCC, PB1 sinks to GND */
            PORTB |= (1 << PB1);
        } else {
            PORTB &= ~(1 << PB1);
        }

        if (counting) {
            for (int i = 0; i <= 9; i++) {
                show_digit(i);
                for (uint8_t t = 0; t < 40; t++) {
                    uint8_t k = scan_key();
                    if (k == 'D') {
                        counting = 0;
                        seg_off();
                        _delay_ms(200);
                        break;
                    }
                    _delay_ms(25);
                }
                if (!counting) break;
            }
            if (counting) _delay_ms(500);
        } else {
            uint8_t k = scan_key();
            if (k == 'C') {
                counting = 1;
                _delay_ms(200);
            } else if (k >= '0' && k <= '9') {
                show_digit(k - '0');
            }
        }
    }
    return 0;
}
