# RISC-V CPU Simulator

A single cycle RV32I CPU simulator in C. It does the full fetch/decode/execute loop, has a 32 entry register file, 64 KiB of main memory, and a small direct mapped L1 cache that tracks its own hit and miss rate.

I wrote this for my computer architecture coursework and then kept polishing it because it's a nice way to keep my low level C and ISA decoding sharp.

## What it does

* Implements every base RV32I instruction (R, I, S, B, U, J types plus ECALL)
* Runs one instruction per cycle through a simple datapath
* Has a 1 KiB direct mapped cache (16 lines of 64 bytes, write through)
* 64 KiB flat memory with byte, halfword, and word access
* ECALL based syscalls for print and halt
* Reports cycle count, instruction count, and cache hit rate after each program

## Building it

Normal build:

```bash
make
./simulator
```

If you want sanitizers on (handy when you're debugging weird memory bugs):

```bash
make asan
./simulator_asan
```

And to clean up:

```bash
make clean
```

## How the pieces fit together

```
┌─────────────────────────────────────────────────────┐
│                    CPU                              │
│  ┌──────────────────────────────────────────────┐   │
│  │  Register File (32 x 32 bit)                 │   │
│  │  PC (program counter), cycle counter         │   │
│  └──────────────────────────────────────────────┘   │
│                      │                              │
│              Fetch / decode / execute loop          │
└─────────────────────────────────────────────────────┘
           │              │              │
           ▼              ▼              ▼
      ┌─────────────────────────────────────────┐
      │         Memory subsystem                │
      │  ┌──────────────────────────────────┐   │
      │  │  L1 cache (1 KiB, direct mapped) │   │
      │  │  16 lines x 64 bytes             │   │
      │  └──────────────────────────────────┘   │
      │                 │                       │
      │                 ▼                       │
      │  ┌──────────────────────────────────┐   │
      │  │  Main memory (64 KiB)            │   │
      │  │  0x0000 to 0xFFFF                │   │
      │  └──────────────────────────────────┘   │
      └─────────────────────────────────────────┘
```

## What's in each file

### CPU (`src/cpu.h`, `src/cpu.c`)

Holds the 32 general purpose registers, the program counter, and a couple of counters for cycles and retired instructions. The main loop just calls fetch, then decode, then execute, until the program halts.

### Decoder (`src/decode.h`, `src/decode.c`)

Recognizes every RV32I format:

* **R type:** ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND
* **I type:** ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI, LB, LH, LW, LBU, LHU, JALR
* **S type:** SB, SH, SW
* **B type:** BEQ, BNE, BLT, BGE, BLTU, BGEU
* **U type:** LUI, AUIPC
* **J type:** JAL
* **System:** ECALL

### Execute (`src/execute.h`, `src/execute.c`)

The actual semantics. ALU ops, loads and stores that go through the cache, branches, jumps, and the two syscalls.

### Memory (`src/memory.h`, `src/memory.c`)

64 KiB of flat little endian memory with bounds checks, plus a loader for putting programs at a given address.

### Cache (`src/cache.h`, `src/cache.c`)

16 lines of 64 bytes, direct mapped, write through. Address layout is:

* offset = bits [5:0]
* index = bits [9:6]
* tag = bits [25:10]

It tracks hits and misses so the simulator can print a hit rate at the end of each program.

## System calls

| a7 (x17) | What it does | Arguments |
|---|---|---|
| 1 | Print a 32 bit signed integer | a0 (x10) holds the value |
| 10 | Halt the CPU | none |

## Test programs

Four short programs ship with the simulator:

1. Fibonacci(10), expecting 55
2. Sum 1 to 100, expecting 5050
3. Factorial of 5, around 120 (it uses repeated addition)
4. A basic arithmetic test for ADD, SUB, and the shifts

Each one runs on its own and prints both the result and the cache stats.

## Things worth pointing out

**Memory safety.** Compiled with `-Wall -Wextra -std=c11`. AddressSanitizer and UBSan builds are one make target away, which caught a couple of off by one bugs early on.

**Performance counters.** Every run prints cycles, instructions, and cache hit rate. It's a nice way to see how loop heavy programs hammer the cache vs. straight line code.

**Encoding details.** Sign extension on immediates, register field extraction, funct3 and funct7 decoding, and the slightly fiddly B and J type offset reconstruction are all in `decode.c`.

## Layout

```
risc-v-simulator/
├── src/
│   ├── main.c          # Entry point, runs the test programs
│   ├── cpu.c / cpu.h
│   ├── decode.c / decode.h
│   ├── execute.c / execute.h
│   ├── memory.c / memory.h
│   └── cache.c / cache.h
├── tests/
│   └── test_programs.h  # Pre assembled test programs
├── Makefile
└── README.md
```

## What a run looks like

```bash
$ make clean && make
gcc -Wall -Wextra -std=c11 -g -o simulator src/main.c src/cpu.c src/decode.c src/execute.c src/memory.c src/cache.c

$ ./simulator
=== RISC-V CPU Simulator ===

Test 1: Fibonacci(10)
Expected output: 55
Actual output: 55

  Cycles: 127, Instructions: 127
  Cache Hits: 45, Misses: 12
  Cache Hit Rate: 79.0%

...
```

## Stuff I might add later

* Pipelined execution with hazard detection
* A bigger, set associative cache with LRU
* More syscalls so it can do real I/O
* RV32M (multiply/divide)
* RV32F (floating point)
* A small debugger: breakpoints and single step
* Per instruction profiling

## References

* [RISC-V spec landing page](https://riscv.org/technical/specifications/)
* [RV32I base ISA PDF](https://riscv.org/wp-content/uploads/2017/05/riscv-spec-v2.2.pdf)
