// fish8 virtual computer
// lm3e

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

#include "opcodes.h"

#define MB (1024 * 1024)

#define REG_COUNT 4
#define REG_A 0
#define REG_B 1
#define REG_C 2
#define REG_D 3

typedef struct
{
    // program counter
    uint32_t PC;

    // registers
    uint8_t reg[REG_COUNT];

    bool RUNNING;
} CPU;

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

        printf("%X:%3d\n", reg, cpu->reg[reg]);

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

        // exit
    case OP_BYE:
        cpu->RUNNING = false;
        break;
    }
}

int main()
{
    // rammm
    uint8_t ram[MB] = {0};

    // create cpu
    CPU cpu = {.PC = 0, .RUNNING = true};

    // little program
    uint8_t program[] = {
        OP_RESET,    REG_A,

        OP_SHOW,     REG_A,

        OP_INC,      REG_A,

        OP_SHOW,     REG_A,

        OP_MOVE,     REG_B, 0xff,

        OP_SHOW,     REG_B,

        OP_INC,      REG_B,

        OP_ADD,      REG_B, 0xff,

        OP_MOVE_REG, REG_A, REG_B,

        OP_SHOW,     REG_A,

        OP_BYE,
    };

    // copy program to ram
    for (int i = 0; i < (sizeof(program) / sizeof(uint8_t)); i++)
    {
        ram[i] = program[i];
    }

    // run
    while (cpu.RUNNING)
    {
        step(&cpu, ram);
    }
}
