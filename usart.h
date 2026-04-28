#ifndef USART_H
#define USART_H

#include <avr/io.h>

/* Initialize USART without interrupt (for TX only) */
void USART_init(void) {
    // Set Baud Rate to 1200 (UBRR = 51 for 1MHz)
    UBRRL = 51;
    UBRRH = 0;
    
    // Enable Transmitter and Receiver
    UCSRB = (1 << RXEN) | (1 << TXEN);
    
    // Set frame: 8 data bits, 1 stop bit, no parity
    #ifdef URSEL  // ATmega32 needs URSEL bit
        UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    #else         // ATmega8 doesn't have URSEL
        UCSRC = (1 << UCSZ1) | (1 << UCSZ0);
    #endif
}

/* Initialize USART with RX interrupt enabled */
void USART_init_with_interrupt(void) {
    // Set Baud Rate
    UBRRL = 51;
    UBRRH = 0;
    
    // Enable RX, TX, and RX Complete Interrupt
    UCSRB = (1 << RXEN) | (1 << TXEN) | (1 << RXCIE);
    
    // Set frame format
    #ifdef URSEL
        UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
    #else
        UCSRC = (1 << UCSZ1) | (1 << UCSZ0);
    #endif
}

/* Send a single character */
void USART_send_char(unsigned char data) {
    while (!(UCSRA & (1 << UDRE)));  // Wait for empty buffer
    UDR = data;
}

/* Send a string */
void USART_send_string(char *str) {
    while (*str) {
        USART_send_char(*str++);
    }
}

/* Blocking receive (polling mode - don't use with interrupts!) */
unsigned char USART_receive_char(void) {
    while (!(UCSRA & (1 << RXC)));
    return UDR;
}

#endif
