        .global __vectors

        .section .text
__vectors:
        rjmp start        ; reset vector

start:
        ldi r16, 0x42     ; valid LDI
loop:
        rjmp loop
