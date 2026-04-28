avr-gcc -mmcu=atmega32 -DF_CPU=1000000UL -Os -o cal1.elf  calc_receive.c                                                                                                                                           
avr-objcopy -O ihex -R .eeprom cal1.elf calc_rec.hex


avr-gcc -mmcu=atmega32 -DF_CPU=1000000UL -Os -o cal2.elf calc_send.c
avr-objcopy -O ihex -R .eeprom cal2.elf calc_send.hex
