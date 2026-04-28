#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

// Common-Anode 7-segment display
// A=PC3, B=PC5, C=PC2, D=PB6, E=PC4, F=PC0, G=PC1
// LOW turns a segment ON
//   --A--
//  F     B
//   --G--
//  E     C
//   --D--
void show_all_off() {
    PORTC |= 0x3F;
    PORTB |= (1 << PB6);
}

void show_number(int num) {
    show_all_off();
    switch(num) {
        case 0: // A,B,C,D,E,F
            PORTC &= ~((1 << PC3)|(1 << PC5)|(1 << PC2)|(1 << PC0)|(1 << PC4));
            PORTB &= ~(1 << PB6);
            break;
        case 1: // B,C
            PORTC &= ~((1 << PC5) | (1 << PC2));
            break;
        case 2: // A,B,G,E,D
            PORTC &= ~((1 << PC3)|(1 << PC5)|(1 << PC1)|(1 << PC4));
            PORTB &= ~(1 << PB6);
            break;
        case 3: // A,B,G,C,D
            PORTC &= ~((1 << PC3)|(1 << PC5)|(1 << PC1)|(1 << PC2));
            PORTB &= ~(1 << PB6);
            break;
        case 4: // F,G,B,C
            PORTC &= ~((1 << PC0)|(1 << PC1)|(1 << PC5)|(1 << PC2));
            break;
        case 5: // A,F,G,C,D
            PORTC &= ~((1 << PC3)|(1 << PC0)|(1 << PC1)|(1 << PC2));
            PORTB &= ~(1 << PB6);
            break;
        case 6: // A,F,G,E,C,D
            PORTC &= ~((1 << PC3)|(1 << PC0)|(1 << PC1)|(1 << PC4)|(1 << PC2));
            PORTB &= ~(1 << PB6);
            break;
        case 7: // A,B,C
            PORTC &= ~((1 << PC3)|(1 << PC5)|(1 << PC2));
            break;
        case 8: // ALL
            PORTC &= ~0x3F;
            PORTB &= ~(1 << PB6);
            break;
        case 9: // A,B,C,D,F,G
            PORTC &= ~((1 << PC3)|(1 << PC5)|(1 << PC2)|(1 << PC0)|(1 << PC1));
            PORTB &= ~(1 << PB6);
            break;
    }
}

int main(void) {
    DDRC |= 0x3F;
    DDRB |= (1 << PB6);

    while(1) {
        for(int i = 0; i <= 9; i++) {
            show_number(i);
            _delay_ms(1000);
        }
    }

    return 0;
}
