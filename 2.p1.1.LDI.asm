        .include "m328pdef.inc"
        .org 0x0000
        rjmp start

start:
        ldi r16, 0xFF
loop:
        rjmp loop
