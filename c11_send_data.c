#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "usart.h"

int main(void) {
	DDRB = 0xFF;
	PORTB &= ~(1<<PB7);
	PORTB = (1<<PB6);
    USART_init();
    
    // The asterisk goes after the type 'char'
    char *a = "The earth is but";
    char *b = " one country";

    while (1) {
        USART_send_string(a);
        USART_send_string(b);
        //USART_send_string("\r\n"); // New line for readability
        
        //_delay_ms(3000); // Wait 2 seconds before repeating
        //USART_send_string("\r\n");
        //USART_send_string("How it is?");
        _delay_ms(3000);
        //USART_send_string("\r\n");
    }
    
    return 0;
}

