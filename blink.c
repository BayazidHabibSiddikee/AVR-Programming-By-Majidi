#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    // Pin 21 = PB3
    DDRB |= (1 << PB3);

    while(1) {
        PORTB |= (1 << PB3);    // PB3 ON
        _delay_ms(500);
        PORTB &= ~(1 << PB3);   // PB3 OFF
        _delay_ms(500);
    }

    return 0;
}
