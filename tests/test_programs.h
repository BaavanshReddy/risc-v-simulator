#ifndef TEST_PROGRAMS_H
#define TEST_PROGRAMS_H

#include <stdint.h>
#include <stddef.h>

// Test 1: Simple constant test - print 42
// Just loads 42 into a0 and prints it
// Expected output: 42
static uint32_t simple_test[] = {
    0x02A00513,  // addi x10, x0, 42      # a0 = 42
    0x00100893,  // addi x17, x0, 1       # a7 = 1 (print syscall)
    0x00000073,  // ecall                 # print a0
    0x00A00893,  // addi a7, zero, 10
    0x00000073,  // ecall: halt
};

// Test 2: Simple addition - print 50 + 92 = 142
// Tests addition and printing
// Expected output: 142
static uint32_t add_test[] = {
    0x03200513,  // addi x10, x0, 50      # a0 = 50
    0x05C00593,  // addi x11, x0, 92      # a1 = 92
    0x00B50533,  // add x10, x10, x11     # a0 = 50 + 92 = 142
    0x00100893,  // addi x17, x0, 1       # a7 = 1
    0x00000073,  // ecall
    0x00A00893,  // addi a7, zero, 10
    0x00000073,  // ecall: halt
};

// Test 3: Shift left - 10 << 2 = 40, then add 15 = 55
// Tests shift operations
// Expected output: 55
static uint32_t shift_test[] = {
    0x00A00513,  // addi x10, x0, 10      # a0 = 10
    0x00251513,  // slli x10, x10, 2      # a0 = 10 << 2 = 40
    0x00F50513,  // addi x10, x10, 15     # a0 = 40 + 15 = 55
    0x00100893,  // addi x17, x0, 1       # a7 = 1
    0x00000073,  // ecall
    0x00A00893,  // addi a7, zero, 10
    0x00000073,  // ecall: halt
};

// Test 4: Subtraction - print 200 - 75 = 125
// Tests subtraction and printing
// Expected output: 125
static uint32_t sub_test[] = {
    0x0C800513,  // addi x10, x0, 200     # a0 = 200
    0x04B00593,  // addi x11, x0, 75      # a1 = 75
    0x40B50533,  // sub x10, x10, x11     # a0 = 200 - 75 = 125
    0x00100893,  // addi x17, x0, 1       # a7 = 1
    0x00000073,  // ecall
    0x00A00893,  // addi a7, zero, 10
    0x00000073,  // ecall: halt
};

typedef struct {
    const char *name;
    uint32_t *program;
    size_t size;
    int expected_output;
} TestProgram;

static TestProgram test_programs[] = {
    {
        "Simple constant (print 42)",
        simple_test,
        sizeof(simple_test) / sizeof(uint32_t),
        42
    },
    {
        "Addition (50 + 92 = 142)",
        add_test,
        sizeof(add_test) / sizeof(uint32_t),
        142
    },
    {
        "Shift and add (10 << 2 + 15 = 55)",
        shift_test,
        sizeof(shift_test) / sizeof(uint32_t),
        55
    },
    {
        "Subtraction (200 - 75 = 125)",
        sub_test,
        sizeof(sub_test) / sizeof(uint32_t),
        125
    },
};

#define NUM_TESTS (sizeof(test_programs) / sizeof(test_programs[0]))

#endif // TEST_PROGRAMS_H
