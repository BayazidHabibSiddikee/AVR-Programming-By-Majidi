#ifndef TWI_SLAVE_H
#define TWI_SLAVE_H

#include <avr/io.h>

void twi_init_slave(unsigned char slave_addr) {
    TWAR = (slave_addr << 1); // Set slave address (shifted for R/W bit)
    TWCR = (1 << TWEN) | (1 << TWEA) | (1 << TWINT);
}

// Listen for Master and return status
unsigned char twi_slave_listen(void) {
    while (!(TWCR & (1 << TWINT))); // Wait for something to happen
    // Check if we were addressed (0xA8 for Read, 0x60 for Write)
    return (TWSR & 0xF8); 
}

void twi_slave_transmit(unsigned char data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)));
}

unsigned char twi_slave_receive(void) {
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

#endif
