_start:
  ldi r1 53
  ldi r2 52

  cmp r1 r2
  brh nz .done
  
  ldi r3 2
  hlt

  .done:
    ldi r3 1
    hlt
