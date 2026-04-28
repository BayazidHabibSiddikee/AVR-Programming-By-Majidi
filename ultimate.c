#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

/* Segment pin definitions */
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

/* Turn all segments OFF (HIGH for common anode) */
static void seg_off(void) {
    PORTC |= seg_A | seg_B | seg_C | seg_E | seg_F | seg_G;
    PORTB |= seg_D;
}

/* Display digit by directly controlling each segment */
static void show_digit(uint8_t d) {
    seg_off();  // Start with all OFF
    
    switch(d) {
        case 0:  // A B C D E F
            PORTC &= ~(seg_A | seg_B | seg_C | seg_E | seg_F);
            PORTB &= ~seg_D;
            break;
            
        case 1:  // B C
            PORTC &= ~(seg_B | seg_C);
            break;
            
        case 2:  // A B D E G
            PORTC &= ~(seg_A | seg_B | seg_E | seg_G);
            PORTB &= ~seg_D;
            break;
            
        case 3:  // A B C D G
            PORTC &= ~(seg_A | seg_B | seg_C | seg_G);
            PORTB &= ~seg_D;
            break;
            
        case 4:  // B C F G
            PORTC &= ~(seg_B | seg_C | seg_F | seg_G);
            break;
            
        case 5:  // A C D F G
            PORTC &= ~(seg_A | seg_C | seg_F | seg_G);
            PORTB &= ~seg_D;
            break;
            
        case 6:  // A C D E F G
            PORTC &= ~(seg_A | seg_C | seg_E | seg_F | seg_G);
            PORTB &= ~seg_D;
            break;
            
        case 7:  // A B C
            PORTC &= ~(seg_A | seg_B | seg_C);
            break;
            
        case 8:  // A B C D E F G (all)
            PORTC &= ~(seg_A | seg_B | seg_C | seg_E | seg_F | seg_G);
            PORTB &= ~seg_D;
            break;
            
        case 9:  // A B C D F G
            PORTC &= ~(seg_A | seg_B | seg_C | seg_F | seg_G);
            PORTB &= ~seg_D;
            break;
            
        default:
            seg_off();
            break;
    }
}

static void keypad_init(void) {
    DDRD |= 0x0F;
    PORTD |= 0x0F;
    DDRD &= ~0x70;
    PORTD |= 0x70;
    DDRB &= ~(1<<PB0);
    PORTB |= (1<<PB0);
}

static uint8_t scan_key(void) {
    for (uint8_t r = 0; r < 4; r++) {
        PORTD |= 0x0F;
        PORTD &= ~(1<<r);
        _delay_us(10);
        
        int8_t col = -1;
        if (!(PIND & (1<<PD4))) col = 0;
        else if (!(PIND & (1<<PD5))) col = 1;
        else if (!(PIND & (1<<PD6))) col = 2;
        else if (!(PINB & (1<<PB0))) col = 3;
        
        if (col >= 0) {
            PORTD |= 0x0F;
            _delay_ms(50);
            return keys[r][col];
        }
    }
    PORTD |= 0x0F;
    return 0;
}

static uint8_t check_ir(void) {
    PORTD |= 0x0F;
    _delay_us(10);
    return (PINB & (1<<PB0)) ? 1 : 0;
}

int main(void) {
    /* Setup 7-segment pins */
    DDRC |= seg_A | seg_B | seg_C | seg_E | seg_F | seg_G;
    DDRB |= seg_D;
    
    keypad_init();
    seg_off();
    
    uint8_t counting = 0;
    uint8_t counter = 0;
    uint16_t delay_counter = 0;
    
    while(1) {
        /* Check IR */
        if (check_ir()) {
            counting = 1;
        }
        
        /* Scan keypad */
        uint8_t key = scan_key();
        
        if (key == 'A') {
            counting = 0;
            counter = 0;
            seg_off();
            _delay_ms(200);
        }
        else if (key == 'C') {
            counting = 1;
            counter = 0;
            _delay_ms(200);
        }
        else if (key == 'D') {
            counting = 0;
            _delay_ms(200);
        }
        else if (key >= '0' && key <= '9') {
            if (!counting) {
                show_digit(key - '0');
                _delay_ms(200);
            }
        }
        
        /* Counting */
        if (counting) {
            show_digit(counter);
            
            delay_counter++;
            if (delay_counter >= 40) {
                delay_counter = 0;
                counter++;
                if (counter > 9) counter = 0;
            }
            _delay_ms(25);
        } else {
            delay_counter = 0;
            _delay_ms(50);
        }
    }
    
    return 0;
}
