#include "cpu.h"
#include "opcodes.h"
#include "stdint.h"
#include <stdio.h>

void step(CPU *cpu, uint8_t ram[])
{
    uint8_t instr = ram[cpu->PC];
    cpu->PC++;

    switch (instr)
    {
        // reset register to 0
    case OP_RESET:
    {
        uint8_t reg = ram[cpu->PC++];

        cpu->reg[reg] = 0;
        break;
    }

        // printf register value
    case OP_SHOW:
    {
        uint8_t reg = ram[cpu->PC++];

        printf("%d\n", cpu->reg[reg]);

        break;
    }
    break;

        // increment
    case OP_INC:
    {
        uint8_t reg = ram[cpu->PC++];

        cpu->reg[reg]++;

        break;
    }

        // decrement
    case OP_DEC:
    {
        uint8_t reg = ram[cpu->PC++];

        cpu->reg[reg]--;

        break;
    }

        // move value to register
    case OP_MOVE:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t value = ram[cpu->PC++];

        cpu->reg[reg] = value;

        break;
    }

        // move register to register
    case OP_MOVE_REG:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t reg2 = ram[cpu->PC++];

        cpu->reg[reg] = cpu->reg[reg2];

        break;
    }

        // math

        // add value to register
    case OP_ADD:
    {
        uint8_t res = ram[cpu->PC++];
        uint8_t value = ram[cpu->PC++];

        cpu->reg[res] += value;

        break;
    }

        // add register to register
    case OP_ADD_REG:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t reg2 = ram[cpu->PC++];

        cpu->reg[reg] += cpu->reg[reg2];

        break;
    }

        // subtract
    case OP_MIN:
    {
        uint8_t res = ram[cpu->PC++];
        uint8_t value = ram[cpu->PC++];

        cpu->reg[res] -= value;

        break;
    }

        // subtract for registers
    case OP_MIN_REG:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t reg2 = ram[cpu->PC++];

        cpu->reg[reg] -= cpu->reg[reg2];

        break;
    }

    case OP_MUL:
    {
        uint8_t res = ram[cpu->PC++];
        uint8_t value = ram[cpu->PC++];

        cpu->reg[res] *= value;

        break;
    }

    case OP_MUL_REG:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t reg2 = ram[cpu->PC++];

        cpu->reg[reg] *= cpu->reg[reg2];

        break;
    }

    case OP_DIV:
    {
        uint8_t res = ram[cpu->PC++];
        uint8_t value = ram[cpu->PC++];

        cpu->reg[res] /= value;

        break;
    }

    case OP_DIV_REG:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t reg2 = ram[cpu->PC++];

        cpu->reg[reg] /= cpu->reg[reg2];

        break;
    }

        // exit
    case OP_BYE:
        cpu->RUNNING = false;
        break;
    }
}
