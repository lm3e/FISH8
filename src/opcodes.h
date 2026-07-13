#pragma once

#define OP_RESET 0x01
#define OP_SHOW 0x02

// +- 1
#define OP_INC 0x03
#define OP_DEC 0x04

// moving
#define OP_MOVE 0x05
#define OP_MOVE_REG 0x06

// math :)
#define OP_ADD 0x07
#define OP_ADD_REG 0x08

#define OP_MIN 0x09
#define OP_MIN_REG 0x0a

#define OP_MUL 0x0b
#define OP_MUL_REG 0x0c

#define OP_DIV 0x0d
#define OP_DIV_REG 0x0e

#define OP_BYE 0xff
