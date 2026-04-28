#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "lcd.h"

#define BUFFER_SIZE 32

volatile char rx_buffer[BUFFER_SIZE];
volatile uint8_t rx_head = 0;
volatile uint8_t rx_tail = 0;

/* RX Interrupt */
ISR(USART_RXC_vect) {
    uint8_t next = (rx_head + 1) % BUFFER_SIZE;
    if (next != rx_tail) {
        rx_buffer[rx_head] = UDR;
        rx_head = next;
    }
}

void USART_init_interrupt(void) {
    UBRRL = 51;
    UBRRH = 0;
    UCSRB = (1 << RXEN) | (1 << TXEN) | (1 << RXCIE);
    
    #ifdef URSEL
        UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    #else
        UCSRC = (1 << UCSZ1) | (1 << UCSZ0);
    #endif
}

void USART_send_char(char c) {
    while (!(UCSRA & (1 << UDRE)));
    UDR = c;
}

uint8_t buffer_available(void) {
    return (rx_head != rx_tail);
}

char buffer_read(void) {
    if (rx_head == rx_tail) return 0;
    char c = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) % BUFFER_SIZE;
    return c;
}

int main(void) {
    USART_init_interrupt();
    LCD_init();
    sei();
    
    LCD_string("USART Ready");
    _delay_ms(1000);
    LCD_clear();
    
    while (1) {
        if (buffer_available()) {
            char c = buffer_read();
            
            if (c == '\r' || c == '\n') {
                LCD_clear();
            } else {
                LCD_char(c);
            }
        }
        
        // Do other tasks here!
        // LED blinking, sensor reading, etc.
    }
    
    return 0;
}

