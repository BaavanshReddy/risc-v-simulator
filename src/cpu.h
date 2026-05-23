#ifndef CPU_H
#define CPU_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t regs[32];  // 32 general-purpose registers
    uint32_t pc;        // Program counter
    uint64_t cycles;    // Total cycle count
    uint64_t instructions;  // Total instruction count
} CPU;

// Forward declarations - will be defined in memory.h and cache.h
typedef struct Memory Memory;
typedef struct Cache Cache;

// Initialize CPU (x0=0, pc=0, counters=0)
void cpu_init(CPU *cpu);

// Main CPU execution loop
void cpu_run(CPU *cpu, Memory *mem, Cache *cache, int max_instructions);

// Print CPU state for debugging
void cpu_print_state(CPU *cpu);

#endif // CPU_H
