#bankdef bank
{
  bits = 64
  addr = 0x00000000
  outp = 0
}

#ruledef
{
  nop => 0x00`16 @ 0x00`48
  hlt => 0x01`16 @ 0x00`48

  add r{rD: u4} r{rA: u4} r{rB: u4} => 0x02`16 @ rD`16 @ rA`16 @ rB`16
  sub r{rD: u4} r{rA: u4} r{rB: u4} => 0x03`16 @ rD`16 @ rA`16 @ rB`16
  and r{rD: u4} r{rA: u4} r{rB: u4} => 0x04`16 @ rD`16 @ rA`16 @ rB`16
  or  r{rD: u4} r{rA: u4} r{rB: u4} => 0x05`16 @ rD`16 @ rA`16 @ rB`16
  xor r{rD: u4} r{rA: u4} r{rB: u4} => 0x06`16 @ rD`16 @ rA`16 @ rB`16
  mul r{rD: u4} r{rA: u4} r{rB: u4} => 0x07`16 @ rD`16 @ rA`16 @ rB`16
  lsh r{rD: u4} r{rA: u4} r{rB: u4} => 0x08`16 @ rD`16 @ rA`16 @ rB`16
  rsh r{rD: u4} r{rA: u4} r{rB: u4} => 0x09`16 @ rD`16 @ rA`16 @ rB`16
  addi r{rD: u4} {imm: u32} => 0x0A`16 @ rD`16 @ imm`32
  subi r{rD: u4} {imm: u32} => 0x0B`16 @ rD`16 @ imm`32
  andi r{rD: u4} {imm: u32} => 0x0C`16 @ rD`16 @ imm`32
  ori  r{rD: u4} {imm: u32} => 0x0D`16 @ rD`16 @ imm`32
  xori r{rD: u4} {imm: u32} => 0x0E`16 @ rD`16 @ imm`32
  muli r{rD: u4} {imm: u32} => 0x0F`16 @ rD`16 @ imm`32
  lshi r{rD: u4} {imm: u32} => 0x10`16 @ rD`16 @ imm`32
  rshi r{rD: u4} {imm: u32} => 0x11`16 @ rD`16 @ imm`32
  ldi  r{rD: u4} {imm: u32} => 0x12`16 @ rD`16 @ imm`32
  jmp  {addr: u32} => 0x13`16 @ 0x00`16 @ addr`32
  brh nz {addr: u32} => 0x14`16 @ 0x00`16 @ addr`32
  brh z {addr: u32} => 0x14`16 @ 0x01`16 @ addr`32
  brh nc {addr: u32} => 0x14`16 @ 0x02`16 @ addr`32
  brh c {addr: u32} => 0x14`16 @ 0x03`16 @ addr`32
  lod r{rD: u4} r{rA: u4} {offset: u6} => 0x15`16 @ rD`16 @ rA`16 @ 0x03`2 @ offset`6 @ 0x00`8
  lod dword r{rD: u4} r{rA: u4} {offset: u6} => 0x15`16 @ rD`16 @ rA`16 @ 0x03`2 @ offset`6 @ 0x00`8
  lod word r{rD: u4} r{rA: u4} {offset: u6} => 0x15`16 @ rD`16 @ rA`16 @ 0x02`2 @ offset`6 @ 0x00`8
  lod byte r{rD: u4} r{rA: u4} {offset: u6} => 0x15`16 @ rD`16 @ rA`16 @ 0x01`2 @ offset`6 @ 0x00`8
  str r{rB: u4} r{rA: u4} {offset: u6} => 0x16`16 @ 0x00`16 @ rA`16 @ 0x03`2 @ offset`6 @ rB`8
  str dword r{rB: u4} r{rA: u4} {offset: u6} => 0x16`16 @ 0x00`16 @ rA`16 @ 0x03`2 @ offset`6 @ rB`8
  str word r{rB: u4} r{rA: u4} {offset: u6} => 0x16`16 @ 0x00`16 @ rA`16 @ 0x02`2 @ offset`6 @ rB`8
  str byte r{rB: u4} r{rA: u4} {offset: u6} => 0x16`16 @ 0x00`16 @ rA`16 @ 0x01`2 @ offset`6 @ rB`8
  ldpc r{rD: u4} => 0x17`16 @ rD`16 @ 0x00`16 @ 0x00`16
  jr r{rB: u4} => 0x18`16 @ 0x00`16 @ 0x00`16 @ rB`16
  jal r{rD: u4} {addr: u32} => 0x19`16 @ rD`16 @ addr`32
  cmp r{rA: u4} r{rB: u4} => 0x03`16 @ 0x00`16 @ rA`16 @ rB`16
  mov r{rD: u4} r{rA: u4} => 0x02`16 @ rD`16 @ rA`16 @ 0x00`16
  call {addr: u32} => 0x19`16 @ 0x0F`16 @ addr`32
  ret => 0x18`16 @ 0x00`16 @ 0x00`16 @ 0x0F`16
  out r{rB: u4} {addr: u16} => 0x1A`16 @ addr`16 @ 0x00`16 @ rB`16
}
