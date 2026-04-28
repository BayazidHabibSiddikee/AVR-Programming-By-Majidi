#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

/*
 * Pin Configuration:
 * 
 * 7-Segment Display (Common VCC / Common Anode - LOW = ON):
 *   seg_A = PC3 (Pin 26)
 *   seg_B = PC5 (Pin 28)
 *   seg_C = PC2 (Pin 25)
 *   seg_D = PB6 (Pin 9)
 *   seg_E = PC4 (Pin 27)
 *   seg_F = PC0 (Pin 23)
 *   seg_G = PC1 (Pin 24)
 *   seg_DP = PC6 (Pin 1 - Reset, cannot use!)
 *
 * 4x4 Keypad:
 *   Rows: PD0(Pin2), PD1(Pin3), PD2(Pin4), PD3(Pin5)
 *   Cols: PD4(Pin6), PD5(Pin11), PD6(Pin12), PB0(Pin14)
 *
 * IR Sensor:
 *   PB0 (Pin 14) - Input with pull-up
 *   (Note: PB0 is shared with Col4 of keypad!)
 *
 * Keypad Layout:
 *   1  2  3  A → A = Reset/Stop everything
 *   4  5  6  B
 *   7  8  9  C → C = Start counting
 *   *  0  #  D → D = Stop counting
 */

/* Segment definitions */
#define seg_A (1<<PC3)
#define seg_B (1<<PC5)
#define seg_C (1<<PC2)
#define seg_D (1<<PB6)
#define seg_E (1<<PC4)
#define seg_F (1<<PC0)
#define seg_G (1<<PC1)

/* Keypad layout */
static const char keys[4][4] = {
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

/* Digit patterns for Common Anode (0=ON, 1=OFF) */
/* Bit order: gfedcba (bit 6 to bit 0) */
static const uint8_t segmap[10] = {
    0b00111111,  // 0: segments a,b,c,d,e,f
    0b00000110,  // 1: segments b,c
    0b01011011,  // 2: segments a,b,d,e,g
    0b01001111,  // 3: segments a,b,c,d,g
    0b01100110,  // 4: segments b,c,f,g
    0b01101101,  // 5: segments a,c,d,f,g
    0b01111101,  // 6: segments a,c,d,e,f,g
    0b00000111,  // 7: segments a,b,c
    0b01111111,  // 8: segments a,b,c,d,e,f,g
    0b01101111   // 9: segments a,b,c,d,f,g
};

/* Turn all segments OFF (HIGH for common anode) */
static void seg_off(void) {
    PORTC |= seg_A | seg_B | seg_C | seg_E | seg_F | seg_G;
    PORTB |= seg_D;
}

/* Display a digit (0-9) */
static void show_digit(uint8_t d) {
    if (d > 9) return;
    
    uint8_t pattern = segmap[d];
    
    /* Since common anode, we need to INVERT the pattern */
    pattern = ~pattern;
    
    /* Clear all segments first */
    seg_off();
    
    /* Set PORTC segments: A(PC3), B(PC5), C(PC2), E(PC4), F(PC0), G(PC1) */
    if (pattern & 0x01) PORTC &= ~seg_A;  // bit 0 = segment a
    if (pattern & 0x02) PORTC &= ~seg_B;  // bit 1 = segment b
    if (pattern & 0x04) PORTC &= ~seg_C;  // bit 2 = segment c
    if (pattern & 0x10) PORTC &= ~seg_E;  // bit 4 = segment e
    if (pattern & 0x20) PORTC &= ~seg_F;  // bit 5 = segment f
    if (pattern & 0x40) PORTC &= ~seg_G;  // bit 6 = segment g
    
    /* Set PORTB segment: D(PB6) */
    if (pattern & 0x08) PORTB &= ~seg_D;  // bit 3 = segment d
}

/* Keypad functions */
static void keypad_init(void) {
    /* Rows (PD0-PD3) as output, start HIGH */
    DDRD |= 0x0F;
    PORTD |= 0x0F;
    
    /* Cols (PD4-PD6, PB0) as input with pull-up */
    DDRD &= ~0x70;  // PD4, PD5, PD6 as input
    PORTD |= 0x70;  // Enable pull-ups
    
    DDRB &= ~(1<<PB0);  // PB0 as input
    PORTB |= (1<<PB0);  // Enable pull-up
}

static int8_t read_col(void) {
    _delay_us(10);
    if (!(PIND & (1<<PD4))) return 0;
    if (!(PIND & (1<<PD5))) return 1;
    if (!(PIND & (1<<PD6))) return 2;
    if (!(PINB & (1<<PB0))) return 3;
    return -1;
}

static uint8_t scan_key(void) {
    for (uint8_t r = 0; r < 4; r++) {
        /* Set all rows HIGH */
        PORTD |= 0x0F;
        
        /* Set current row LOW */
        PORTD &= ~(1<<r);
        
        /* Check columns */
        int8_t c = read_col();
        if (c >= 0) {
            /* Key found, debounce and return */
            _delay_ms(50);
            PORTD |= 0x0F;  // Restore rows
            return keys[r][c];
        }
    }
    
    /* Restore all rows HIGH */
    PORTD |= 0x0F;
    return 0;
}

int main(void) {
    /* Initialize 7-segment pins as output */
    DDRC |= seg_A | seg_B | seg_C | seg_E | seg_F | seg_G;
    DDRB |= seg_D;
    
    /* Initialize keypad */
    keypad_init();
    
    /* Turn off all segments initially */
    seg_off();
    
    uint8_t counting = 0;
    uint8_t counter = 0;
    uint8_t ir_counting = 0;
    
    while(1) {
        /* Check IR sensor (PB0) - if HIGH, start counting */
        if (PINB & (1<<PB0)) {
            if (!ir_counting) {
                ir_counting = 1;
                counting = 1;
            }
        } else {
            ir_counting = 0;
        }
        
        /* Scan keypad */
        uint8_t key = scan_key();
        
        if (key == 'A') {
            /* Reset everything */
            counting = 0;
            counter = 0;
            seg_off();
            _delay_ms(200);
        }
        else if (key == 'C') {
            /* Start counting */
            counting = 1;
            counter = 0;
            _delay_ms(200);
        }
        else if (key == 'D') {
            /* Stop counting */
            counting = 0;
            _delay_ms(200);
        }
        else if (key >= '0' && key <= '9') {
            /* Display pressed digit */
            if (!counting) {
                show_digit(key - '0');
            }
        }
        
        /* Counting mode */
        if (counting) {
            show_digit(counter);
            _delay_ms(1000);
            
            counter++;
            if (counter > 9) {
                counter = 0;
            }
        }
    }
    
    return 0;
}

