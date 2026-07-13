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

void memdump(uint8_t ram[], size_t size)
{
    printf("Memory map:\n");
    for (int i = 0; i < size; i++)
    {
        // something like hexdump?
        // got it from here:
        // https://rosettacode.org/wiki/Hex_dump#C
        if (i % 4 == 0)
            putchar(' ');

        if (i % 16 == 0)
            putchar('\n');

        printf("%02X", ram[i]);
    }
    putchar('\n');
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

        OP_SHOW,  REG_A,

        OP_INC,   REG_A,

        OP_SHOW,  REG_A,

        OP_MUL,   REG_A, 0x08,

        OP_SHOW,  REG_A,

        OP_DIV,   REG_A, 0x02,

        OP_SHOW,  REG_A,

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
