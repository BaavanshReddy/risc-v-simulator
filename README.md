# RISC-V CPU simulator

This C11 program runs four short RV32I examples, one instruction per simulated cycle. It models 32 integer registers, 64 KiB of memory and a 1 KiB direct-mapped cache. The counters describe the simulated machine.

## Run the checks

```sh
make test
make test-asan
```

The second command requires AddressSanitizer and UndefinedBehaviorSanitizer. The runner exits with an error if a result or instruction count differs from the fixture.

| Program | Register a0 at halt | Instructions | Cache hits / misses |
| --- | ---: | ---: | ---: |
| Load a constant | 42 | 5 | 4 / 1 |
| Add 50 and 92 | 142 | 7 | 6 / 1 |
| Shift 10 left by two bits and add 15 | 55 | 7 | 6 / 1 |
| Subtract 75 from 200 | 125 | 7 | 6 / 1 |

Each program starts with a cold cache and fits inside a single 64-byte line. The first fetch misses and the rest hit. These short programs exercise arithmetic and termination. They provide little information about cache behavior on longer workloads.

## Follow one instruction

Start with the [encoded programs](tests/test_programs.h). The [CPU loop](src/cpu.c) fetches a word through the [cache](src/cache.c), [decodes it](src/decode.c), then [executes it](src/execute.c). The loop resets x0 after each instruction.

Two simulator-specific ECALL conventions end each example. Setting a7 to 1 prints a0. Setting a7 to 10 halts. Without the second call the simulator would continue fetching until it reached its instruction limit.
