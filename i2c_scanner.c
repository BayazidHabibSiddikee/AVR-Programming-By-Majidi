#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "twi_master.h"
#include "usart.h"  // For debugging output

void i2c_scan(void) {
    USART_send_string("Scanning I2C bus...\r\n");
    
    for (uint8_t addr = 1; addr < 127; addr++) {
        twi_start();
        uint8_t status = twi_write(addr << 1);
        twi_stop();
        
        if (status == 0) {  // ACK received
            char buffer[32];
            sprintf(buffer, "Found device at 0x%02X\r\n", addr);
            USART_send_string(buffer);
        }
        _delay_ms(10);
    }
    USART_send_string("Scan complete\r\n");
}

int main(void) {
    USART_init();
    twi_init_master();
    _delay_ms(100);
    
    i2c_scan();
    
    while(1);
}
