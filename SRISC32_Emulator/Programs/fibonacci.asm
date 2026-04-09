BUFFER_INDEX_OFFSET = 16
BUFFER_INDEX_WIDTH = 16

BUFFER_OFFSET = 0
BUFFER_WIDTH = 16

_start:
  ldi r1 0
  ldi r2 1
  ldi r4 0
  .loop:
    add r3 r2 r1
    mov r1 r2
    mov r2 r3

    addi r3 48
    or r3 r3 r4
    out r3 0
    addi r4 0x10000

    jmp .loop
