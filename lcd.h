#ifndef LCD_H
#define LCD_H

#include <avr/io.h>
#include <util/delay.h>

// Hardware Connections
#define LCD_DATA_PORT PORTC
#define LCD_DATA_DDR  DDRC
#define LCD_CTRL_PORT PORTD
#define LCD_CTRL_DDR  DDRD
#define RS PD5
#define RW PD6
#define EN PD7

void LCD_cmd(unsigned char cmd) {
    LCD_DATA_PORT = cmd;
    LCD_CTRL_PORT &= ~(1 << RS); 
    LCD_CTRL_PORT &= ~(1 << RW); 
    LCD_CTRL_PORT |= (1 << EN);  
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << EN);
    _delay_ms(2);                
}

void LCD_char(unsigned char data) {
    LCD_DATA_PORT = data;
    LCD_CTRL_PORT |= (1 << RS);  
    LCD_CTRL_PORT &= ~(1 << RW); 
    LCD_CTRL_PORT |= (1 << EN);
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << EN);
    _delay_ms(2);
}

// FIX: Standard Clear (No arguments)
void LCD_clear(void) {
    LCD_cmd(0x01); // Hardware command to clear full display
    _delay_ms(2);
}

void LCD_gotoxy(unsigned char x, unsigned char y) {
    unsigned char firstcharad[] = {0x80, 0xC0};
    LCD_cmd(firstcharad[y] + x);
}

// FIX: Row Clear (Renamed to avoid conflict)
void LCD_clear_row(unsigned char row) {
    if(row <= 1) {
        LCD_gotoxy(0, row);
        for(int i = 0; i < 16; i++) {
            LCD_char(' ');
        }
        LCD_gotoxy(0, row);
    }
}



void LCD_init(void) {
    LCD_DATA_DDR = 0xFF;         
    LCD_CTRL_DDR |= (1<<RS)|(1<<RW)|(1<<EN); 
    _delay_ms(20);               
    
    LCD_cmd(0x38); // 8-bit, 2 lines
    LCD_cmd(0x0C); // Display ON
    LCD_cmd(0x06); // Entry mode
    LCD_clear();   // Use the new clear
}

void LCD_string(char *str) {
    while(*str) {
        LCD_char(*str++);
    }
}

#endif
