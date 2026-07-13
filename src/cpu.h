#include "reg.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    // registers
    uint8_t reg[REG_COUNT];
    uint16_t reg16[REG16_COUNT];

    // special
    uint16_t PC;
    bool EQ;
    bool RUNNING;
} CPU;

void step(CPU *cpu, uint8_t ram[]);
