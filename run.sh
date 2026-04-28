avr-gcc -mmcu=atmega8 -Os -o test.elf test.c; avr-objcopy -O ihex -R .eeprom test.elf test.hex; avrdude -c stk500v1 -p m8 -P /dev/ttyACM0 -b 19200 -B 250 -F -V -U flash:w:test.hex:i
