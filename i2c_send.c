#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include "twi_master.h"

// Find actual addresses using I2C scanner!
#define LCD1_ADDR 0x3f  // Change after scanning
#define LCD2_ADDR 0x27  // Change after scanning

// PCF8574 pin mapping (typical for I2C LCD modules)
#define LCD_RS    (1 << 0)  // P0
#define LCD_RW    (1 << 1)  // P1
#define LCD_EN    (1 << 2)  // P2
#define LCD_BL    (1 << 3)  // P3 (backlight)
#define LCD_D4    (1 << 4)  // P4
#define LCD_D5    (1 << 5)  // P5
#define LCD_D6    (1 << 6)  // P6
#define LCD_D7    (1 << 7)  // P7

void LCD_WriteByte(uint8_t addr, uint8_t data) {
    twi_start();
    twi_write(addr << 1);
    twi_write(data | LCD_BL);  // Keep backlight ON
    twi_stop();
}

void LCD_EnablePulse(uint8_t addr, uint8_t data) {
    LCD_WriteByte(addr, data | LCD_EN);
    _delay_us(1);
    LCD_WriteByte(addr, data & ~LCD_EN);
    _delay_us(50);
}

void LCD_SendNibble(uint8_t addr, uint8_t nibble, uint8_t rs) {
    uint8_t data = (nibble & 0xF0) | (rs ? LCD_RS : 0);
    LCD_EnablePulse(addr, data);
}

void LCD_SendCommand(uint8_t addr, uint8_t cmd) {
    LCD_SendNibble(addr, cmd & 0xF0, 0);        // High nibble
    LCD_SendNibble(addr, (cmd << 4) & 0xF0, 0); // Low nibble
    _delay_us(100);
}

void LCD_SendData(uint8_t addr, uint8_t data) {
    LCD_SendNibble(addr, data & 0xF0, 1);        // High nibble
    LCD_SendNibble(addr, (data << 4) & 0xF0, 1); // Low nibble
    _delay_us(100);
}

void LCD_Init(uint8_t addr) {
    _delay_ms(50);  // Wait for LCD power-up
    
    // Initialize to 4-bit mode
    LCD_SendNibble(addr, 0x30, 0);
    _delay_ms(5);
    LCD_SendNibble(addr, 0x30, 0);
    _delay_us(150);
    LCD_SendNibble(addr, 0x30, 0);
    LCD_SendNibble(addr, 0x20, 0);  // Set to 4-bit mode
    
    // Configure display
    LCD_SendCommand(addr, 0x28);  // 4-bit, 2 lines, 5x8 font
    LCD_SendCommand(addr, 0x0C);  // Display ON, cursor OFF
    LCD_SendCommand(addr, 0x06);  // Entry mode: increment, no shift
    LCD_SendCommand(addr, 0x01);  // Clear display
    _delay_ms(2);
}

void LCD_Print(uint8_t addr, char* str) {
    while (*str) {
        LCD_SendData(addr, *str++);
    }
}

void LCD_SetCursor(uint8_t addr, uint8_t row, uint8_t col) {
    uint8_t address = (row == 0) ? 0x80 : 0xC0;
    LCD_SendCommand(addr, address + col);
}

void LCD_Clear(uint8_t addr) {
    LCD_SendCommand(addr, 0x01);
    _delay_ms(2);
}

int main(void) {
    // Software VCC/GND (if needed)
    DDRB |= (1 << PB0) | (1 << PB1);
    PORTB |= (1 << PB1);   // VCC
    PORTB &= ~(1 << PB0);  // GND
    
    // Initialize I2C
    twi_init_master();
    _delay_ms(100);
    
    // Initialize both LCDs
    LCD_Init(LCD1_ADDR);
    LCD_Init(LCD2_ADDR);
    
    while (1) {
        // LCD 1
        LCD_Clear(LCD1_ADDR);
        LCD_SetCursor(LCD1_ADDR, 0, 0);
        LCD_Print(LCD1_ADDR, "Bayazid: LCD 1");
        LCD_SetCursor(LCD1_ADDR, 1, 0);
        LCD_Print(LCD1_ADDR, "Line 2 Test");
        
        // LCD 2
        LCD_Clear(LCD2_ADDR);
        LCD_SetCursor(LCD2_ADDR, 0, 0);
        LCD_Print(LCD2_ADDR, "System: Active");
        LCD_SetCursor(LCD2_ADDR, 1, 0);
        LCD_Print(LCD2_ADDR, "I2C Working!");
        
        _delay_ms(2000);
    }
    
    return 0;
}
