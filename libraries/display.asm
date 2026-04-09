SCREEN_PORT = 0

POSITION_OFFSET = 0
POSITION_BIT_WIDTH = 8

COLOR_BIT_OFFSET = 8
COLOR_BIT_WIDTH = 6

SCREEN_SELECT_X_OFFSET = 14
SCREEN_SELECT_X_BIT_WIDTH = 1

SCREEN_SELECT_Y_OFFSET = 15
SCREEN_SELECT_Y_BIT_WIDTH = 1

SET_ENABLE_BIT_OFFSET = 16
SET_ENABLE_BIT_WIDTH = 1

CHAR_BIT_OFFSET = 17
CHAR_BIT_WIDTH = 7

draw_Pixel:
  

putc: ; r1 = pos, r2 = char
  mov r3 r1

  mov r4 r2
  lshi r4 CHAR_BIT_OFFSET
  or r3 r3 r4

  ldi r4 1
  lshi r4 SET_ENABLE_BIT_OFFSET
  or r3 r3 r4

  out r3 SCREEN_PORT

  xor r3 r3 r3
  out r3 SCREEN_PORT

  ret

println: ; r1 = pos, r2 = char*, r3 = length
  str byte r1 r10 0
  addi r10 1

  str word r2 r10 0
  addi r10 2

  str byte r3 r10 0
  addi r10 1 

  ldi r8 0
  mov r7 r2
  mov r9 r3

  .loop: 
    add r6 r7 r8

    lod byte r2 r6 0

    str dword r15 r10 0
    addi r10 4

    call putc

    subi r10 4
    lod dword r15 r10 0

    addi r1 1
    addi r8 1
    cmp r8 r9
    brh z .end
    jmp .loop

  .end:

    subi r10 1
    lod byte r3 r10 0

    subi r10 2
    lod word r2 r10 0

    subi r10 1
    lod byte r1 r10 0

    ret
