#define F_CPU 1000000UL
#include <avr/io.h>
#include <util/delay.h>

// Full 16-element map (0-9, then special symbols)
// PD7 is used as Software Ground (GND), so bit 7 is always 0.
const unsigned char full_seg_map[] = {
    0x3F, // 0: '0'
    0x06, // 1: '1'
    0x5B, // 2: '2'
    0x4F, // 3: '3'
    0x66, // 4: '4'
    0x6D, // 5: '5'
    0x7D, // 6: '6'
    0x07, // 7: '7'
    0x7F, // 8: '8'
    0x6F, // 9: '9'
    0x49, // 10: '/' (shown as triple bar)
    0x54, // 11: '*' (shown as 'n')
    0x40, // 12: '-' (middle bar)
    0x78, // 13: '+' (shown as 't')
    0x48, // 14: '=' (double bar)
    0x39  // 15: 'C' (for ON/C)
};

int main(void) {
    // 1. Setup 7-Segment (PORTD)
    DDRD = 0xFF;  // All Output
    PORTD = 0x00; // PD7 is GND, others start OFF

    // 2. Setup Keypad (PORTC)
    DDRC = 0x0F;  // PC0-3 Rows Out, PC4-7 Cols In
    PORTC = 0xF0; // Pull-ups on PC4-7

    // Keypad Logic Array [Row][Col] mapping to full_seg_map index
    // Based on your image layout:
    int key_grid[4][4] = {
        {7, 8, 9, 10}, // Row A (PC0): 7, 8, 9, /
        {4, 5, 6, 11}, // Row B (PC1): 4, 5, 6, *
        {1, 2, 3, 12}, // Row C (PC2): 1, 2, 3, -
        {15, 0, 14, 13} // Row D (PC3): C, 0, =, +
    };

    while(1) {
        for (int r = 0; r < 4; r++) {
            // Drive Row r LOW
            PORTC = ~(1 << r) & 0x0F; 
            PORTC |= 0xF0; // Keep pull-ups active
            _delay_us(10);

            for (int c = 0; c < 4; c++) {
                // Check if Column c (PC4-7) is LOW
                if (!(PINC & (1 << (c + 4)))) {
                    
                    int map_index = key_grid[r][c];
                    PORTD = full_seg_map[map_index]; 
                    
                    _delay_ms(250); // Debounce delay
                }
            }
        }
    }
}
