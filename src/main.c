#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"
#include "memory.h"
#include "cache.h"
#include "../tests/test_programs.h"

int main(void) {
    printf("=== RISC-V CPU Simulator ===\n\n");

    size_t failures = 0;
    for (size_t i = 0; i < NUM_TESTS; i++) {
        TestProgram *test = &test_programs[i];

        printf("Test %zu: %s\n", i + 1, test->name);
        printf("Expected output: %d\n", test->expected_output);
        printf("Actual output: ");
        fflush(stdout);

        // Initialize CPU, Memory, and Cache
        CPU cpu;
        Memory mem;
        Cache cache;

        cpu_init(&cpu);
        mem_init(&mem);
        cache_init(&cache);

        // Load program at address 0
        mem_load_program(&mem, test->program, test->size, 0);

        // Run CPU for up to 10000 instructions (safety limit)
        cpu_run(&cpu, &mem, &cache, 10000);

        printf("\n");

        // These fixtures are straight-line programs ending with a halt.
        if (cpu.instructions != test->size || cpu.regs[17] != 10 ||
            (int32_t)cpu.regs[10] != test->expected_output || cpu.regs[0] != 0) {
            fprintf(stderr, "FAILED: %s (result or termination mismatch)\n", test->name);
            failures++;
        }

        printf("  Cycles: %" PRIu64 ", Instructions: %" PRIu64 "\n", cpu.cycles, cpu.instructions);
        printf("  Cache Hits: %" PRIu64 ", Misses: %" PRIu64 "\n", cache.hits, cache.misses);

        if (cache.hits + cache.misses > 0) {
            double hit_rate = (double)cache.hits / (cache.hits + cache.misses) * 100.0;
            printf("  Cache Hit Rate: %.1f%%\n", hit_rate);
        }

        printf("\n");
    }

    printf("=== All Tests Complete ===\n");

    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
