#ifndef TWI_MASTER_H
#define TWI_MASTER_H

#include <avr/io.h>

// Calculation for 100kHz at 8MHz
// TWBR = ((F_CPU / F_SCL) - 16) / 2
#define TWI_BIT_RATE 32 

void twi_init_master(void) {
    TWBR = TWI_BIT_RATE;
    TWSR = 0x00; // Prescaler = 1
}

void twi_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT))); // Wait for start to be sent
}

void twi_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    // No while loop needed for STOP
}

void twi_write(unsigned char data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT))); // Wait for transmission
}

unsigned char twi_read_ack(void) {
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

unsigned char twi_read_nack(void) {
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

#endif
