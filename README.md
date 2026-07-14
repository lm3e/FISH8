# FISH8

![fish logo](assets/fish.png "hello!")

**FISH8** is a small 8-bit virtual computer written in C

You can write simple **asm-like** programs for it and add new features.

## Spec:

- 1KB ram
- 6 CPU registers:
  - A,B,C,D **(8 bit)**
  - X,Y **(16 bit)**
- 20+ CPU instructions

### Example program:

```
OP_RESET REG_A
OP_MOVE  REG_A 0x01
OP_SHOW  REG_A
OP_BYE
```

This program resets register A, sets it to 1, prints its value, and exits.

### Assembler

I also made an **assembler** to make coding easier, you can write code like this:

```python <- just for highlight
RESET A
# Sets value of A to 1
MOV   A 0x01
SHOW  A
# Quits
BYE
```

and compile it using [this tool.](/fish8-asm/)

This program is the same program as [above.](#example-program)

_Happy fishing! :)_
