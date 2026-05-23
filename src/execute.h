#ifndef EXECUTE_H
#define EXECUTE_H

#include <stdint.h>
#include <stdbool.h>
#include "decode.h"
#include "cpu.h"
#include "memory.h"
#include "cache.h"

// Execute a decoded instruction
// Returns true if execution should continue, false if halted
bool execute(CPU *cpu, Memory *mem, Cache *cache, DecodedInstr instr);

#endif // EXECUTE_H
