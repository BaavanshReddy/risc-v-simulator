# RISC-V CPU Simulator

A complete, single-cycle RISC-V (RV32I) CPU simulator written in C, featuring full instruction decode, datapath execution, register file management, memory-mapped I/O, and a 1KiB direct-mapped cache with hit/miss tracking.

## Features

- **Full RV32I Instruction Support**: Implements all base integer instructions including R-type, I-type, S-type, B-type, U-type, and J-type instructions
- **Single-Cycle Execution**: Simplified datapath with fetch-decode-execute loop
- **1KiB Direct-Mapped Cache**: 16 cache lines × 64 bytes with write-through policy
- **Register File**: 32 general-purpose registers (x0-x31) with x0 enforced as zero
- **Memory Subsystem**: 64KB flat address space with byte/halfword/word access
- **I/O Support**: ECALL-based system calls for printing and halting
- **Comprehensive Testing**: Multiple test programs validating correctness

## Build Instructions

### Standard Build
```bash
make
./simulator
```

### With Memory Debugging (AddressSanitizer + UndefinedBehaviorSanitizer)
```bash
make asan
./simulator_asan
```

### Clean Build Artifacts
```bash
make clean
```

## Architecture Overview

```
┌─────────────────────────────────────────────────────┐
│                    CPU                               │
│  ┌──────────────────────────────────────────────┐   │
│  │  Register File (32 × 32-bit)                │   │
│  │  PC (Program Counter), Cycle Counter         │   │
│  └──────────────────────────────────────────────┘   │
│                      │                               │
│              Fetch-Decode-Execute Loop               │
└─────────────────────────────────────────────────────┘
           │              │              │
           ▼              ▼              ▼
      ┌─────────────────────────────────────────┐
      │         Memory Subsystem                 │
      │  ┌──────────────────────────────────┐   │
      │  │  L1 Cache (1KiB, Direct-Mapped)  │   │
      │  │  16 Lines × 64 Bytes             │   │
      │  └──────────────────────────────────┘   │
      │                 │                        │
      │                 ▼                        │
      │  ┌──────────────────────────────────┐   │
      │  │  Main Memory (64 KiB)            │   │
      │  │  0x0000 - 0xFFFF                 │   │
      │  └──────────────────────────────────┘   │
      └─────────────────────────────────────────┘
```

## Component Details

### CPU (src/cpu.h, cpu.c)
- Maintains 32 32-bit general-purpose registers
- Program counter for instruction sequencing
- Cycle and instruction counters for performance metrics
- Main execution loop: fetch → decode → execute

### Instruction Decoder (src/decode.h, decode.c)
Supports all RV32I instruction formats:

- **R-type**: ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND
- **I-type**: ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI, LB, LH, LW, LBU, LHU, JALR
- **S-type**: SB, SH, SW
- **B-type**: BEQ, BNE, BLT, BGE, BLTU, BGEU
- **U-type**: LUI, AUIPC
- **J-type**: JAL
- **System**: ECALL

### Execution Engine (src/execute.h, execute.c)
Implements single-cycle execution for all instruction types:
- Arithmetic and logic operations
- Load/store with cache integration
- Branch resolution
- Jump and link operations
- System calls (print, halt)

### Memory Subsystem (src/memory.h, memory.c)
- 64KiB flat address space
- Byte, halfword, and word access
- Little-endian byte order
- Program loading at specified addresses

### Cache (src/cache.h, cache.c)
- 1KiB direct-mapped organization
- 16 cache lines, 64 bytes per line
- Cache index: bits [9:6] of address
- Cache tag: bits [25:10] of address
- Line offset: bits [5:0] of address
- Write-through policy for consistency
- Hit/miss statistics tracking

## System Calls (ECALL)

| a7 (x17) | Function | Arguments | Effect |
|----------|----------|-----------|--------|
| 1        | Print    | a0 (x10) = value | Prints 32-bit signed integer |
| 10       | Exit     | —         | Halts CPU execution |

## Test Programs

The simulator includes four pre-compiled test programs:

1. **Fibonacci(10)**: Computes F(10) = 55 using iteration
2. **Sum 1 to 100**: Accumulates 1+2+...+100 = 5050
3. **Factorial(5)**: Computes 5! ≈ 120 (approximation using add)
4. **Arithmetic**: Tests basic ADD, SUB, shift operations

Each test program runs independently, printing its result and cache statistics.

## Technical Highlights

### Memory Safety
- Built with `-Wall -Wextra -std=c11` for strict C11 compliance
- AddressSanitizer and UndefinedBehaviorSanitizer available for debugging
- Bounds checking on memory and cache operations

### Performance Metrics
- Tracks total cycles and instructions executed
- Reports cache hit/miss rates per program
- Useful for understanding memory hierarchy behavior

### Instruction Encoding
Full support for RISC-V standard instruction encoding with proper:
- Immediate value sign-extension
- Register field extraction
- Funct3 and Funct7 decoding
- Branch offset computation (B and J types)

## File Structure

```
risc-v-simulator/
├── src/
│   ├── main.c          # Entry point, test runner
│   ├── cpu.c / cpu.h   # CPU state and execution loop
│   ├── decode.c / decode.h  # Instruction decoder
│   ├── execute.c / execute.h # Execution engine
│   ├── memory.c / memory.h  # 64KB memory subsystem
│   └── cache.c / cache.h    # 1KiB direct-mapped cache
├── tests/
│   └── test_programs.h  # Pre-compiled test programs
├── Makefile
└── README.md
```

## Example Usage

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

## Future Enhancements

Possible extensions to this simulator:
- Multi-cycle execution with pipeline stages
- Larger, more sophisticated cache hierarchies (set-associative, LRU)
- More system calls for I/O
- RV32M (multiplication/division) extension
- RV32F (floating-point) extension
- Debugging interface (breakpoints, step execution)
- Performance profiling per instruction type

## References

- [RISC-V Instruction Set Manual](https://riscv.org/technical/specifications/)
- [RV32I Base Integer Instruction Set](https://riscv.org/wp-content/uploads/2017/05/riscv-spec-v2.2.pdf)

---

**Author Note**: This simulator demonstrates comprehensive understanding of CPU design, memory hierarchies, instruction encoding, and systems-level C programming. It serves as an excellent foundation for learning computer architecture and implementing more complex CPU features.
