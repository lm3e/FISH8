#include "cpu.h"
#include "opcodes.h"
#include "stdint.h"
#include <stdbool.h>
#include <stdint.h>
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

        // 8 or 16 bit register?
        if (reg < 4)
        {
            cpu->reg[reg] = 0;
        }
        else
        {
            cpu->reg16[reg] = 0;
        }
        break;
    }

        // printf register value
    case OP_SHOW:
    {
        uint8_t reg = ram[cpu->PC++];

        if (reg < 4)
        {
            printf("%d\n", cpu->reg[reg]);
        }
        else
        {
            printf("%x\n", cpu->reg16[reg]);
        };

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

        if (reg < 4)
        {
            // OP_MOVE, A, 0x01
            uint8_t value = ram[cpu->PC++];
            cpu->reg[reg] = value;
        }
        else
        {
            // OP_MOVE, X, 0x00, 0x01
            uint16_t value = ram[cpu->PC++] << 8;
            value |= ram[cpu->PC++];

            cpu->reg16[reg] = value;
        }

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
    case OP_SUB:
    {
        uint8_t res = ram[cpu->PC++];
        uint8_t value = ram[cpu->PC++];

        cpu->reg[res] -= value;

        break;
    }

        // subtract for registers
    case OP_SUB_REG:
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

    // ram
    case OP_STORE:
    {
        uint8_t reg = ram[cpu->PC++];

        // high endian addressing
        // 0x00 0x01 => 0x0001
        uint16_t addr = ram[cpu->PC++] << 8;
        addr |= ram[cpu->PC++];

        ram[addr] = cpu->reg[reg];

        break;
    }

    case OP_LOAD:
    {
        uint8_t reg = ram[cpu->PC++];

        uint16_t addr = ram[cpu->PC++] << 8;
        addr |= ram[cpu->PC++];

        cpu->reg[reg] = ram[addr];

        break;
    }

    case OP_JUMP:
    {
        uint16_t addr = ram[cpu->PC++] << 8;
        addr |= ram[cpu->PC++];

        cpu->PC = addr;

        break;
    }

    case OP_CMP:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t cmp = ram[cpu->PC++];

        if (cpu->reg[reg] == cmp)
        {
            cpu->EQ = true;
        }
        else
        {
            cpu->EQ = false;
        }

        break;
    }

    case OP_CMP_REG:
    {
        uint8_t reg = ram[cpu->PC++];
        uint8_t reg2 = ram[cpu->PC++];

        if (cpu->reg[reg] == cpu->reg[reg2])
        {
            cpu->EQ = true;
        }
        else
        {
            cpu->EQ = false;
        }

        break;
    }

    case OP_JE:
    {
        uint16_t addr = ram[cpu->PC++] << 8;
        addr |= ram[cpu->PC++];

        if (cpu->EQ)
            cpu->PC = addr;

        break;
    }

    case OP_JNE:
    {
        uint16_t addr = ram[cpu->PC++] << 8;
        addr |= ram[cpu->PC++];

        if (!cpu->EQ)
            cpu->PC = addr;

        break;
    }

        // special

    case OP_GET_PC:
    {
        uint8_t reg = ram[cpu->PC++];

        cpu->reg16[reg] = cpu->PC;

        break;
    }

        // exit
    case OP_BYE:
        cpu->RUNNING = false;
        break;
    }
}
