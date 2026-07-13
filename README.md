# FISH8

![fish logo](assets/fish.png "hello!")

FISH8 is small 8 bit virtual computer written in C

You can write simple asm-like programs for it and add new features eaisly.

## Spec:
- 1KB ram
- 6 CPU registers:
    - A,B,C,D **(8 bit)**
    - X,Y     **(16 bit)**
- 20+ CPU instructions

### Example program:
```
OP_RESET REG_A
OP_MOVE  REG_A 0x01
OP_SHOW  REG_A
OP_BYE
```

This program sets register A to 1 and prints value of register A.
