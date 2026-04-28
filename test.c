#define F_CPU 1000000UL                                                                                                                                                                                          
#include <avr/io.h>                                                                                                                                                                                              
#include <util/delay.h>                                                                                                                                                                                          
																																																				
/* 7-segment pin definitions */                                                                                                                                                                                  
#define seg_A (1<<PC3)                                                                                                                                                                                           
#define seg_B (1<<PC5)                                                                                                                                                                                           
#define seg_C (1<<PC2)                                                                                                                                                                                           
#define seg_D (1<<PB6)                                                                                                                                                                                           
#define seg_E (1<<PC4)                                                                                                                                                                                           
#define seg_F (1<<PC0)                                                                                                                                                                                           
#define seg_G (1<<PC1)                                                                                                                                                                                           
																																																				
/* IR sensor pin */                                                                                                                                                                                              
#define IR_PIN PB0                                                                                                                                                                                               
																																																				
/* Keypad 4th column pin */                                                                                                                                                                                      
#define COL4_PIN PB1                                                                                                                                                                                             
																																																				
/* Keypad layout */                                                                                                                                                                                              
static const char keys[4][4] = {                                                                                                                                                                                 
   {'1','2','3','A'},                                                                                                                                                                                           
   {'4','5','6','B'},                                                                                                                                                                                           
   {'7','8','9','C'},                                                                                                                                                                                           
   {'*','0','#','D'}                                                                                                                                                                                            
};                                                                                                                                                                                                               
																																																				
/* Turn all segments OFF (common anode display) */                                                                                                                                                               
static void seg_off(void) {                                                                                                                                                                                      
   PORTC |= seg_A | seg_B | seg_C | seg_E | seg_F | seg_G;                                                                                                                                                      
   PORTB |= seg_D;                                                                                                                                                                                              
}                                                                                                                                                                                                                
																																																				
/* Show one digit on 7-segment */                                                                                                                                                                                
static void show_digit(uint8_t d) {                                                                                                                                                                              
   seg_off();                                                                                                                                                                                                   
																																																				
   switch(d) {                                                                                                                                                                                                  
	   case 0:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_B | seg_C | seg_E | seg_F);                                                                                                                                                   
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   case 1:                                                                                                                                                                                                  
		   PORTC &= ~(seg_B | seg_C);                                                                                                                                                                           
		   break;                                                                                                                                                                                               
																																																				
	   case 2:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_B | seg_E | seg_G);                                                                                                                                                           
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   case 3:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_B | seg_C | seg_G);                                                                                                                                                           
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   case 4:                                                                                                                                                                                                  
		   PORTC &= ~(seg_B | seg_C | seg_F | seg_G);                                                                                                                                                           
		   break;                                                                                                                                                                                               
																																																				
	   case 5:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_C | seg_F | seg_G);                                                                                                                                                           
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   case 6:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_C | seg_E | seg_F | seg_G);                                                                                                                                                   
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   case 7:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_B | seg_C);                                                                                                                                                                   
		   break;                                                                                                                                                                                               
																																																				
	   case 8:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_B | seg_C | seg_E | seg_F | seg_G);                                                                                                                                           
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   case 9:                                                                                                                                                                                                  
		   PORTC &= ~(seg_A | seg_B | seg_C | seg_F | seg_G);                                                                                                                                                   
		   PORTB &= ~seg_D;                                                                                                                                                                                     
		   break;                                                                                                                                                                                               
																																																				
	   default:                                                                                                                                                                                                 
		   seg_off();                                                                                                                                                                                           
		   break;                                                                                                                                                                                               
   }                                                                                                                                                                                                            
}                                                                                                                                                                                                                
																																																				
/* Keypad initialization                                                                                                                                                                                         
  Rows: PD0-PD3 outputs                                                                                                                                                                                         
  Cols: PD4-PD6 + PB1 inputs with pull-ups                                                                                                                                                                      
*/                                                                                                                                                                                                               
static void keypad_init(void) {                                                                                                                                                                                  
   /* Rows output */                                                                                                                                                                                            
   DDRD |= 0x0F;                                                                                                                                                                                                
   PORTD |= 0x0F;                                                                                                                                                                                               
																																																				
   /* Columns PD4,PD5,PD6 input with pull-up */                                                                                                                                                                 
   DDRD &= ~0x70;                                                                                                                                                                                               
   PORTD |= 0x70;                                                                                                                                                                                               
																																																				
   /* PB1 as keypad column input with pull-up */                                                                                                                                                                
   DDRB &= ~(1<<COL4_PIN);                                                                                                                                                                                      
   PORTB |= (1<<COL4_PIN);                                                                                                                                                                                      
																																																				
   /* PB0 as IR input with pull-up */                                                                                                                                                                           
   DDRB &= ~(1<<IR_PIN);                                                                                                                                                                                        
   PORTB |= (1<<IR_PIN);                                                                                                                                                                                        
}                                                                                                                                                                                                                
																																																				
/* Scan keypad once, return pressed key or 0 */                                                                                                                                                                  
static uint8_t scan_key(void) {                                                                                                                                                                                  
   for (uint8_t r = 0; r < 4; r++) {                                                                                                                                                                            
	   PORTD |= 0x0F; // all rows high                                                                                                                                                                          
	   PORTD &= ~(1 << r); // one row low                                                                                                                                                                       
	   _delay_us(10);                                                                                                                                                                                           
																																																				
	   int8_t col = -1;                                                                                                                                                                                         
																																																				
	   if (!(PIND & (1<<PD4))) col = 0;                                                                                                                                                                         
	   else if (!(PIND & (1<<PD5))) col = 1;                                                                                                                                                                    
	   else if (!(PIND & (1<<PD6))) col = 2;                                                                                                                                                                    
	   else if (!(PINB & (1<<COL4_PIN))) col = 3;                                                                                                                                                               
																																																				
	   if (col >= 0) {                                                                                                                                                                                          
		   PORTD |= 0x0F;                                                                                                                                                                                       
		   _delay_ms(30); // debounce                                                                                                                                                                           
																																																				
		   /* Wait until key released */                                                                                                                                                                        
		   while (!(PIND & (1<<PD4)) ||                                                                                                                                                                         
				  !(PIND & (1<<PD5)) ||                                                                                                                                                                         
				  !(PIND & (1<<PD6)) ||                                                                                                                                                                         
				  !(PINB & (1<<COL4_PIN))) {                                                                                                                                                                    
			   _delay_ms(5);                                                                                                                                                                                    
		   }                                                                                                                                                                                                    
																																																				
		   return keys[r][col];                                                                                                                                                                                 
	   }                                                                                                                                                                                                        
   }                                                                                                                                                                                                            
																																																				
   PORTD |= 0x0F;                                                                                                                                                                                               
   return 0;                                                                                                                                                                                                    
}                                                                                                                                                                                                                
																																																				
/* IR sensor check                                                                                                                                                                                               
  LOW = object detected                                                                                                                                                                                         
  HIGH = no object                                                                                                                                                                                              
*/                                                                                                                                                                                                               
static uint8_t check_ir(void) {                                                                                                                                                                                  
   return !(PINB & (1<<IR_PIN));                                                                                                                                                                                
}                                                                                                                                                                                                                
																																																				
int main(void) {                                                                                                                                                                                                 
   /* 7-segment pins as output */                                                                                                                                                                               
   DDRC |= seg_A | seg_B | seg_C | seg_E | seg_F | seg_G;                                                                                                                                                       
   DDRB |= seg_D;                                                                                                                                                                                               
																																																				
   keypad_init();                                                                                                                                                                                               
   seg_off();                                                                                                                                                                                                   
																																																				
   uint8_t counting = 0;                                                                                                                                                                                        
   uint8_t counter = 0;                                                                                                                                                                                         
   uint16_t tick = 0;                                                                                                                                                                                           
																																																				
   while (1) {                                                                                                                                                                                                  
	   uint8_t key = scan_key();                                                                                                                                                                                
																																																				
	   /* Key functions */                                                                                                                                                                                      
	   if (key == 'A') {                                                                                                                                                                                        
		   counting = 0;                                                                                                                                                                                        
		   counter = 0;                                                                                                                                                                                         
		   tick = 0;                                                                                                                                                                                            
		   seg_off();                                                                                                                                                                                           
		   _delay_ms(150);                                                                                                                                                                                      
	   }                                                                                                                                                                                                        
	   else if (key == 'C') {                                                                                                                                                                                   
		   counting = 1;                                                                                                                                                                                        
		   counter = 0;                                                                                                                                                                                         
		   tick = 0;                                                                                                                                                                                            
		   show_digit(counter);                                                                                                                                                                                 
		   _delay_ms(150);                                                                                                                                                                                      
	   }                                                                                                                                                                                                        
	   else if (key == 'D') {                                                                                                                                                                                   
		   counting = 0;                                                                                                                                                                                        
		   _delay_ms(150);                                                                                                                                                                                      
	   }                                                                                                                                                                                                        
	   else if (key >= '0' && key <= '9') {                                                                                                                                                                     
		   if (!counting) {                                                                                                                                                                                     
			   show_digit(key - '0');                                                                                                                                                                           
			   _delay_ms(150);                                                                                                                                                                                  
		   }                                                                                                                                                                                                    
	   }                                                                                                                                                                                                        
																																																				
	   /* IR starts counting */                                                                                                                                                                                 
	   if (check_ir()) {                                                                                                                                                                                        
		   if (!counting) {                                                                                                                                                                                     
			   counting = 1;                                                                                                                                                                                    
			   counter = 0;                                                                                                                                                                                     
			   tick = 0;                                                                                                                                                                                        
		   }                                                                                                                                                                                                    
	   }                                                                                                                                                                                                        
																																																				
	   /* Counting mode */                                                                                                                                                                                      
	   if (counting) {                                                                                                                                                                                          
		   show_digit(counter);                                                                                                                                                                                 
																																																				
		   tick++;                                                                                                                                                                                              
		   if (tick >= 40) { // about 1 second (40 x 25ms)                                                                                                                                                      
			   tick = 0;                                                                                                                                                                                        
			   counter++;                                                                                                                                                                                       
			   if (counter > 9) {                                                                                                                                                                               
				   counter = 0;                                                                                                                                                                                 
			   }                                                                                                                                                                                                
		   }                                                                                                                                                                                                    
																																																				
		   _delay_ms(25);                                                                                                                                                                                       
	   } else {                                                                                                                                                                                                 
		   _delay_ms(25);                                                                                                                                                                                       
	   }                                                                                                                                                                                                        
   }                                                                                                                                                                                                            
}                                                                                                                                                                                                                
```                 
