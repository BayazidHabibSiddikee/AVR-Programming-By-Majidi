#include <avr/io.h>
#define MOSI 5
#define SCK 7
#define SS 4

void spi_init(){
	DDRB = (1<< MOSI) | (1<<SCK) | (1<<SS);
	SPCR = (1 <<SPE) | (1<<MSTR) | (1<<SPR0);
	//spi_execute(0x09,bin); //
}

void spi_delay_ms(uint16_t ms) {
    // Simple delay loop - works on any AVR MCU
    while (ms--) {
        volatile uint16_t i;
        for (i = 0; i < 1000; i++);
    }
}
	
void spi_execute(unsigned char address, unsigned char data) {
    PORTB &= ~(1 << PB4);    // 1. Pull CS LOW to start
    
    SPDR = address;          // 2. Send Byte 1 (Command)
    while(!(SPSR & (1<<SPIF)));
    
    SPDR = data;             // 3. Send Byte 2 (Value)
    while(!(SPSR & (1<<SPIF)));
    
    PORTB |= (1 << PB4);     // 4. Pull CS HIGH to finish (This "Latches" the data)
}
