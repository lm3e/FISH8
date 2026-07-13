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
    // counts to 16
    uint8_t program[] = {
        OP_RESET, REG_A,

        OP_INC,   REG_A,

        OP_SHOW,  REG_A,

        OP_CMP,   REG_A, 0x10,

        OP_JNE,   0x00,  0x02,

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
