#!/bin/bash

echo "=== ATmega32 Connection Test ==="
echo ""

echo "Testing with different baud rates..."

for BAUD in 19200 9600 4800; do
    echo ""
    echo "Trying baud rate: $BAUD"
    avrdude -c avrisp -p m32 -P /dev/ttyACM0 -b $BAUD 2>&1 | grep -i signature
    
    if [ $? -eq 0 ]; then
        echo "✓ Success with baud rate $BAUD"
        break
    fi
done

echo ""
echo "If all failed, check:"
echo "1. ATmega32 power (pins 10, 30 to 5V; pins 11, 31 to GND)"
echo "2. Programming pins (6→11, 7→12, 8→13, 9→10)"
echo "3. 10µF capacitor on Arduino Uno (RESET to GND)"
echo "4. Chip is firmly inserted in breadboard"
