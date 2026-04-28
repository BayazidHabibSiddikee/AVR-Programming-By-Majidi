#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdlib.h>
#include "usart.h"

// 7-segment patterns (Common Cathode: 1=ON)
// If Common Anode, invert these with ~ operator
const unsigned char seg_map[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F, // 0-9
    0x40, 0x00, 0x40, 0x00, 0x49, 0x39  // -(dash), blank, -, blank, E, C
};

// Keypad layout
const int key_grid[4][4] = {
    {7, 8, 9, 10},   // 7 8 9 /
    {4, 5, 6, 11},   // 4 5 6 *
    {1, 2, 3, 12},   // 1 2 3 -
    {15, 0, 14, 13}  // C 0 = +
};

// Send long number as string
void USART_send_number(long n) {
    char buffer[16];
    sprintf(buffer, "%ld", n);
    USART_send_string(buffer);
}

// Scan keypad and return key (0-15) or -1 if no key
int scan_keypad(void) {
    for (int r = 0; r < 4; r++) {
        // Drive row LOW, others HIGH
        PORTC = (~(1 << r) & 0x0F) | 0xF0;
        _delay_us(10);
        
        for (int c = 0; c < 4; c++) {
            if (!(PINC & (1 << (c + 4)))) {
                // Key pressed, wait for release
                while (!(PINC & (1 << (c + 4)))) {
                    _delay_ms(10);
                }
                _delay_ms(50); // Debounce
                return key_grid[r][c];
            }
        }
    }
    return -1; // No key pressed
}

// Display digit on 7-segment
void display_digit(int digit) {
    if (digit >= 0 && digit <= 15) {
        PORTB = seg_map[digit];
    } else {
        PORTB = 0x00; // Blank
    }
}

// Display error pattern (E)
void display_error(void) {
    PORTB = 0x79; // Pattern for 'E'
}

int main(void) {
    // Keypad: PC0-3 = Rows (Output), PC4-7 = Cols (Input with pullup)
    DDRC = 0x0F;
    PORTC = 0xF0;
    
    // 7-Segment Display: PORTB (Output)
    DDRB = 0xFF;
    PORTB = 0x00;
    
    // Misc pins
    DDRD |= (1 << PD3) | (1 << PD4);
    PORTD &= ~(1 << PD4);
    PORTD |= (1 << PD3);
    
    USART_init();
    
    USART_send_string("Calculator Ready\r\n");
    
    long operand1 = 0;
    long operand2 = 0;
    char current_op = 0;    // 0=none, 10=/, 11=*, 12=-, 13=+
    uint8_t entering_op2 = 0;
    uint8_t show_result = 0;
    
    display_digit(0); // Show 0 initially
    
    while (1) {
        int key = scan_keypad();
        
        if (key == -1) continue; // No key pressed
        
        // Show key on display
        display_digit(key);
        
        // --- DIGIT KEYS (0-9) ---
        if (key >= 0 && key <= 9) {
            if (show_result) {
                // Start new calculation
                operand1 = key;
                operand2 = 0;
                current_op = 0;
                entering_op2 = 0;
                show_result = 0;
            } else if (!entering_op2) {
                // Building first operand
                operand1 = (operand1 * 10) + key;
                if (operand1 > 9999) operand1 = 9999; // Limit
            } else {
                // Building second operand
                operand2 = (operand2 * 10) + key;
                if (operand2 > 9999) operand2 = 9999;
            }
            
            USART_send_char(key + '0');
        }
        
        // --- OPERATOR KEYS (+, -, *, /) ---
        else if (key >= 10 && key <= 13) {
            // If there was a previous operation, calculate it first
            if (current_op != 0 && entering_op2) {
                long result = 0;
                uint8_t error = 0;
                
                switch (current_op) {
                    case 10: // Divide
                        if (operand2 != 0) result = operand1 / operand2;
                        else error = 1;
                        break;
                    case 11: result = operand1 * operand2; break;
                    case 12: result = operand1 - operand2; break;
                    case 13: result = operand1 + operand2; break;
                }
                
                if (error) {
                    display_error();
                    USART_send_string(" Error\r\n");
                    operand1 = 0;
                    operand2 = 0;
                    current_op = 0;
                    entering_op2 = 0;
                    _delay_ms(1000);
                    display_digit(0);
                    continue;
                } else {
                    operand1 = result;
                    operand2 = 0;
                }
            }
            
            current_op = key;
            entering_op2 = 1;
            show_result = 0;
            
            char op_chars[] = {'/', '*', '-', '+'};
            USART_send_char(op_chars[key - 10]);
        }
        
        // --- EQUALS KEY (=) ---
        else if (key == 14) {
            if (current_op != 0 && entering_op2) {
                long result = 0;
                uint8_t error = 0;
                
                switch (current_op) {
                    case 10: // Divide
                        if (operand2 != 0) result = operand1 / operand2;
                        else error = 1;
                        break;
                    case 11: result = operand1 * operand2; break;
                    case 12: result = operand1 - operand2; break;
                    case 13: result = operand1 + operand2; break;
                }
                
                USART_send_char('=');
                
                if (error) {
                    display_error();
                    USART_send_string("Error (Div/0)\r\n");
                    _delay_ms(1500);
                    
                    operand1 = 0;
                    operand2 = 0;
                    current_op = 0;
                    entering_op2 = 0;
                    show_result = 0;
                    display_digit(0);
                } else {
					//USART_send_string("\r\n");
                    USART_send_number(result);
                    USART_send_string("\r\n");
                    
                    // Show last digit of result on display
                    int last_digit = abs(result % 10);
                    display_digit(last_digit);
                    USART_send_number(result);
                    USART_send_string("\r\n");
                    
                    // Store result for chain calculations
                    operand1 = result;
                    operand2 = 0;
                    current_op = 0;
                    entering_op2 = 0;
                    show_result = 1;
                }
            }
        }
        
        // --- CLEAR KEY (C) ---
        else if (key == 15) {
            operand1 = 0;
            operand2 = 0;
            current_op = 0;
            entering_op2 = 0;
            show_result = 0;
            
            USART_send_string("\r\nCLEAR\r\n");
            PORTB = 0x00;
            _delay_ms(200);
            display_digit(0);
        }
        
        _delay_ms(50); // Small delay between keys
    }
    return 0;
}
