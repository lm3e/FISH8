#pragma once

// system
#define OP_RESET 0x01
#define OP_SHOW 0x02

// +- 1
#define OP_INC 0x03
#define OP_DEC 0x04

// moving
#define OP_MOVE 0x05
#define OP_MOVE_REG 0x06

// math
#define OP_ADD 0x07
#define OP_ADD_REG 0x08

#define OP_SUB 0x09
#define OP_SUB_REG 0x0a

#define OP_MUL 0x0b
#define OP_MUL_REG 0x0c

#define OP_DIV 0x0d
#define OP_DIV_REG 0x0e

// ram
#define OP_STORE 0x0f
#define OP_LOAD 0x10

#define OP_JUMP 0x11

// comparing
#define OP_CMP 0x12
#define OP_CMP_REG 0x13

#define OP_JE 0x14
#define OP_JNE 0x15

// special
#define OP_GET_PC 0xfe

#define OP_BYE 0xff
