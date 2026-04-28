avr-gcc -mmcu=atmega32 -DF_CPU=1000000UL -Os -o counter.elf test_proteus.c                                                                                                                                                
avr-objcopy -O ihex -R .eeprom counter.elf test.hex
