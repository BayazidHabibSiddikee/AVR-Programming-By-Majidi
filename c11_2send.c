
#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "usart.h"

int main(void) {
	DDRD = 0xFF;
	PORTD &= ~(1<<PD4);
	PORTD = (1<<PD3);
    USART_init();
    
    // The asterisk goes after the type 'char'
    char *a = "The earth is but one country";

    while (1) {
        USART_send_string(a);
        USART_send_string("\r\n"); // New line for readability
        
        //_delay_ms(3000); // Wait 2 seconds before repeating
        //USART_send_string("\r\n");
        //USART_send_string("How it is?");
        _delay_ms(6000);
        USART_send_string("How it is?");
        USART_send_string("\r\n");
        
        _delay_us(4000);
        USART_send_string("It's awesome");
    }
    
    return 0;
}
