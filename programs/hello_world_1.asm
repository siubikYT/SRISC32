ldi r10 0x2000 ; init stack at 0x2000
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
  ldi r1 0
  mov r2 r11
  ldi r3 11

  call println

  hlt
