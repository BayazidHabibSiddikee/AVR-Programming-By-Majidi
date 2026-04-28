avr-gcc -mmcu=atmega32 -DF_CPU=1000000UL -Os -o c1.elf  c22_2recieve.c                                                                                                                                           
avr-objcopy -O ihex -R .eeprom c1.elf recieve.hex


avr-gcc -mmcu=atmega32 -DF_CPU=1000000UL -Os -o c2.elf c11_2send.c
avr-objcopy -O ihex -R .eeprom c2.elf send.hex
