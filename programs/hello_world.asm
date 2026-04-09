ldi r11 0x1000 ; Pointer to string
ldi r12 11 ; String len

_data:
  ldi r13 8
  str byte r13 r11 0

  ldi r13 5
  str byte r13 r11 1

  ldi r13 12
  str byte r13 r11 2
  
  ldi r13 12
  str byte r13 r11 3

  ldi r13 15
  str byte r13 r11 4

  xor r13 r13 r13
  str byte r13 r11 5

  ldi r13 23
  str byte r13 r11 6

  ldi r13 15
  str byte r13 r11 7

  ldi r13 18
  str byte r13 r11 8

  ldi r13 12
  str byte r13 r11 9

  ldi r13 4
  str byte r13 r11 10

_start:
  ldi r6 0

  .loop:
    add r7 r6 r11
    lod byte r2 r7 0
    mov r1 r6

    call putc
    addi r6 1
    cmp r6 r12
    brh z .end
    jmp .loop

  .end:
    hlt
