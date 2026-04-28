#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"   
#include "usart.h" 

int main(void) {
	DDRB = 0xFF;
	PORTB &= ~(1<<PB7);
	PORTB = (1<<PB6);
    LCD_init();
    USART_init();
    
    LCD_string("Waiting for TX...");
    _delay_ms(1000);
    LCD_clear(); // Now matches the void definition

    while (1) {
        unsigned char received = USART_receive_char();
        //unsigned char received2 = USART_receive_char();
        
        if (received == '\r' || received == '\n') {
            LCD_clear();
        } else {
            LCD_char(received);
        }
    }
    return 0;
}

