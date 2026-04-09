ldi r1 0
ldi r2 1
loop:
add r3 r2 r1
mov r1 r2
mov r2 r3
jmp loop
