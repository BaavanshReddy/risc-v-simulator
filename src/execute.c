#include "execute.h"
#include "cpu.h"
#include "memory.h"
#include "cache.h"
#include <stdio.h>


bool execute(CPU *cpu, Memory *mem, Cache *cache, DecodedInstr instr) {
    uint32_t rs1_val = cpu->regs[instr.rs1];
    uint32_t rs2_val = cpu->regs[instr.rs2];
    uint32_t result = 0;
    bool should_branch = false;
    bool pc_updated = false;

    switch (instr.opcode) {
        // U-type
        case OP_LUI:
            result = (uint32_t)instr.imm << 12;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_AUIPC:
            result = cpu->pc + ((uint32_t)instr.imm << 12);
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        // J-type
        case OP_JAL:
            cpu->regs[instr.rd] = cpu->pc + 4;
            cpu->pc = cpu->pc + instr.imm;
            pc_updated = true;
            break;

        case OP_JALR:
            result = cpu->pc + 4;
            cpu->pc = (rs1_val + instr.imm) & ~1;
            cpu->regs[instr.rd] = result;
            pc_updated = true;
            break;

        // Branch
        case OP_BEQ:
            should_branch = (rs1_val == rs2_val);
            break;
        case OP_BNE:
            should_branch = (rs1_val != rs2_val);
            break;
        case OP_BLT:
            should_branch = ((int32_t)rs1_val < (int32_t)rs2_val);
            break;
        case OP_BGE:
            should_branch = ((int32_t)rs1_val >= (int32_t)rs2_val);
            break;
        case OP_BLTU:
            should_branch = (rs1_val < rs2_val);
            break;
        case OP_BGEU:
            should_branch = (rs1_val >= rs2_val);
            break;

        // Load
        case OP_LB: {
            uint32_t addr = rs1_val + instr.imm;
            int8_t byte = (int8_t)mem_read_byte(mem, addr);
            cpu->regs[instr.rd] = (uint32_t)byte;
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_LH: {
            uint32_t addr = rs1_val + instr.imm;
            int16_t half = (int16_t)mem_read_half(mem, addr);
            cpu->regs[instr.rd] = (uint32_t)half;
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_LW: {
            uint32_t addr = rs1_val + instr.imm;
            cpu->regs[instr.rd] = cache_read_word(cache, mem, addr);
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_LBU: {
            uint32_t addr = rs1_val + instr.imm;
            cpu->regs[instr.rd] = (uint32_t)mem_read_byte(mem, addr);
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_LHU: {
            uint32_t addr = rs1_val + instr.imm;
            cpu->regs[instr.rd] = (uint32_t)mem_read_half(mem, addr);
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        // Store
        case OP_SB: {
            uint32_t addr = rs1_val + instr.imm;
            mem_write_byte(mem, addr, (uint8_t)rs2_val);
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_SH: {
            uint32_t addr = rs1_val + instr.imm;
            mem_write_half(mem, addr, (uint16_t)rs2_val);
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_SW: {
            uint32_t addr = rs1_val + instr.imm;
            cache_write_word(cache, mem, addr, rs2_val);
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        // Arithmetic Immediate
        case OP_ADDI:
            result = rs1_val + instr.imm;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SLTI:
            result = ((int32_t)rs1_val < instr.imm) ? 1 : 0;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SLTIU:
            result = (rs1_val < (uint32_t)instr.imm) ? 1 : 0;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_XORI:
            result = rs1_val ^ instr.imm;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_ORI:
            result = rs1_val | instr.imm;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_ANDI:
            result = rs1_val & instr.imm;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SLLI:
            result = rs1_val << (instr.imm & 0x1F);
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SRLI:
            result = rs1_val >> (instr.imm & 0x1F);
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SRAI: {
            int32_t signed_val = (int32_t)rs1_val;
            result = (uint32_t)(signed_val >> (instr.imm & 0x1F));
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        // Arithmetic Register
        case OP_ADD:
            result = rs1_val + rs2_val;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SUB:
            result = rs1_val - rs2_val;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SLL:
            result = rs1_val << (rs2_val & 0x1F);
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SLT:
            result = ((int32_t)rs1_val < (int32_t)rs2_val) ? 1 : 0;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SLTU:
            result = (rs1_val < rs2_val) ? 1 : 0;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_XOR:
            result = rs1_val ^ rs2_val;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SRL:
            result = rs1_val >> (rs2_val & 0x1F);
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_SRA: {
            int32_t signed_val = (int32_t)rs1_val;
            result = (uint32_t)(signed_val >> (rs2_val & 0x1F));
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        case OP_OR:
            result = rs1_val | rs2_val;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        case OP_AND:
            result = rs1_val & rs2_val;
            cpu->regs[instr.rd] = result;
            cpu->pc += 4;
            pc_updated = true;
            break;

        // System calls
        case OP_ECALL: {
            uint32_t a7 = cpu->regs[17];  // a7 (x17) for function code
            if (a7 == 1) {
                // Print integer: a0 (x10) contains the value
                printf("%d\n", (int32_t)cpu->regs[10]);
            } else if (a7 == 10) {
                // Halt
                return false;
            }
            cpu->pc += 4;
            pc_updated = true;
            break;
        }

        default:
            // Unknown instruction, advance pc
            cpu->pc += 4;
            pc_updated = true;
            break;
    }

    // Handle branches that need updating
    if (!pc_updated) {
        if (should_branch) {
            cpu->pc = cpu->pc + instr.imm;
        } else {
            cpu->pc += 4;
        }
    }

    return true;
}
