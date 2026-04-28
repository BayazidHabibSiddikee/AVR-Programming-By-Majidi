   avr-gcc -mmcu=atmega8 -DF_CPU=1000000UL -Os -o counter.elf main.c                                                                                                                                                
   avr-objcopy -O ihex -R .eeprom counter.elf counter.hex                                                                                                                                                           
   avrdude -c stk500v1 -p m8 -P /dev/ttyACM0 -b 19200 -B 250 -U flash:w:counter.hex:i
