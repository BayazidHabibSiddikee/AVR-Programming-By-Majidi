avr-gcc -mmcu=atmega32 -DF_CPU=8000000UL -Os -o spi.elf i2c_send.c                                                                                                                                               
avr-objcopy -O ihex -R .eeprom spi.elf i2c.hex 
