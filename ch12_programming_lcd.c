#include <avr/io.h>
#define F_CPU 1000000UL
#include <util/delay.h>
#include "lcd.h"

int main(void) {

    while (1) {
        // Loop forever
        LCD_init();

		// Write to both lines
		LCD_gotoxy(0, 0);
		LCD_string("Row 0: Fixed");
		LCD_gotoxy(0, 1);
		LCD_string("Row 1: Clear Me");

		_delay_ms(2000);

		// Clear only the bottom row
		LCD_clear_row(1); 
		
		LCD_string("Row 1: Updated!");
		}
    return 0;
}
