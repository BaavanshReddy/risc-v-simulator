#ifndef DECODE_H
#define DECODE_H

#include <stdint.h>

typedef enum {
    INSTR_R,  // Register-to-register
    INSTR_I,  // Immediate
    INSTR_S,  // Store
    INSTR_B,  // Branch
    INSTR_U,  // Upper immediate
    INSTR_J   // Jump
} InstrType;

typedef enum {
    OP_UNKNOWN,
    // U-type
    OP_LUI, OP_AUIPC,
    // J-type
    OP_JAL,
    // I-type jumps and branches
    OP_JALR,
    OP_BEQ, OP_BNE, OP_BLT, OP_BGE, OP_BLTU, OP_BGEU,
    // I-type loads
    OP_LB, OP_LH, OP_LW, OP_LBU, OP_LHU,
    // S-type stores
    OP_SB, OP_SH, OP_SW,
    // I-type arithmetic
    OP_ADDI, OP_SLTI, OP_SLTIU, OP_XORI, OP_ORI, OP_ANDI,
    // I-type shifts
    OP_SLLI, OP_SRLI, OP_SRAI,
    // R-type arithmetic
    OP_ADD, OP_SUB, OP_SLL, OP_SLT, OP_SLTU, OP_XOR, OP_SRL, OP_SRA, OP_OR, OP_AND,
    // System
    OP_ECALL
} OpCode;

typedef struct {
    uint32_t raw;       // Raw instruction word
    OpCode opcode;      // Decoded opcode
    uint32_t rd;        // Destination register
    uint32_t rs1;       // Source register 1
    uint32_t rs2;       // Source register 2
    int32_t imm;        // Immediate value (sign-extended)
    uint32_t funct3;    // Function code 3
    uint32_t funct7;    // Function code 7
    InstrType type;     // Instruction type
} DecodedInstr;

// Decode a raw 32-bit instruction word
DecodedInstr decode(uint32_t raw);

#endif // DECODE_H
