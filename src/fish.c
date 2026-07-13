/*
fish8 virtual computer
https://github.com/lm3e/FISH8
*/

#include "cpu.h"
#include "reg.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

#include "opcodes.h"

// 1 KB of ramm
#define KB 1024

void ramdump(uint8_t ram[])
{
    printf("Memory dump:\n");

    for (size_t i = 0; i < KB; i++)
    {
        if (i % 16 == 0)
        {
            printf("%04X: ", (unsigned int)i);
        }

        printf("%02X ", ram[i]);

        if (i % 16 == 15)
        {
            printf("\n");
        }
    }

    printf("\n");
}

int main()
{
    // rammm
    uint8_t ram[KB] = {0};

    // create cpu
    CPU cpu = {.PC = 0, .RUNNING = true};

    // little program
    uint8_t program[] = {
        OP_RESET, REG_A,

        OP_MOVE,  REG_A, 0x10,

        OP_SHOW,  REG_A,

        OP_STORE, REG_A, 0x00, 0x30,

        OP_LOAD,  REG_B, 0x00, 0x30,

        OP_SHOW,  REG_B,

        OP_MOVE,  REG_X, 0x01, 0x01,

        OP_SHOW,  REG_X,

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
