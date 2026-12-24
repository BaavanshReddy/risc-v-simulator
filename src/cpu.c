#include <inttypes.h>
#include "cpu.h"
#include "decode.h"
#include "execute.h"
#include "memory.h"
#include "cache.h"
#include <stdio.h>

void cpu_init(CPU *cpu) {
    for (int i = 0; i < 32; i++) {
        cpu->regs[i] = 0;
    }
    cpu->pc = 0;
    cpu->cycles = 0;
    cpu->instructions = 0;
}

void cpu_run(CPU *cpu, Memory *mem, Cache *cache, int max_instructions) {
    int count = 0;

    while (count < max_instructions) {
        // Fetch instruction from cache
        uint32_t raw = cache_read_word(cache, mem, cpu->pc);

        // Decode
        DecodedInstr instr = decode(raw);

        // Execute
        bool continue_exec = execute(cpu, mem, cache, instr);

        // Always enforce x0 = 0
        cpu->regs[0] = 0;

        cpu->instructions++;
        cpu->cycles++;

        if (!continue_exec) {
            break;  // ECALL halt
        }

        count++;
    }
}

void cpu_print_state(CPU *cpu) {
    printf("PC: 0x%08x\n", cpu->pc);
    printf("Instructions: %" PRIu64 ", Cycles: %" PRIu64 "\n", cpu->instructions, cpu->cycles);
    printf("Registers:\n");
    for (int i = 0; i < 32; i++) {
        if (i % 4 == 0) printf("\n  ");
        printf("x%2d=0x%08x  ", i, cpu->regs[i]);
    }
    printf("\n");
}
