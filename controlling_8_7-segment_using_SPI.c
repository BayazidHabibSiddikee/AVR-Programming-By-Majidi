#define F_CPU 1000000UL // Ensure this matches your actual clock
#include <avr/io.h>
#include <util/delay.h>
#include "spi_execute.h"

int main(void) {
    DDRB |= (1 << PB4) | (1 << PB5) | (1 << PB7);
    
    spi_init();
    spi_execute(0x09, 0xFF); // Decode Mode: Code B for all digits (0-7)
    spi_execute(0x0A, 0x08); // Intensity: Mid-level
    spi_execute(0x0B, 0x07); // Scan Limit: Display all 8 digits (0-7)
    spi_execute(0x0C, 0x01); // Shutdown: Normal Operation
    spi_execute(0x0F, 0x00); // Display Test: OFF

    unsigned int count = 1;

    while (1) {
        // Break the 'count' into digits for the MAX7221
        // Digit 1 (Address 0x01)
        spi_execute(0x01, count % 10);          
        // Digit 2 (Address 0x02)
        spi_execute(0x02, (count / 10) % 10);    
        // Digit 3 (Address 0x03)
        spi_execute(0x03, (count / 100) % 10);   

        spi_delay_ms(5);
        
        count++;
        if (count > 255) count = 1; // Reset after 2^8 - 1
        
        // Clear higher digits if they aren't used (optional)
        for(int i = 4; i <= 8; i++) {
            spi_execute(i, 0xF); // 0xF is the 'Blank' code in Code B
        }
    }
    return 0;
}
