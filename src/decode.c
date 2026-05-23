#include "decode.h"

static int32_t sign_extend(uint32_t val, int bits) {
    int32_t shift = 32 - bits;
    return (int32_t)(val << shift) >> shift;
}

DecodedInstr decode(uint32_t raw) {
    DecodedInstr instr = {0};
    instr.raw = raw;
    instr.opcode = OP_UNKNOWN;

    uint32_t opcode_bits = raw & 0x7F;
    instr.funct3 = (raw >> 12) & 0x7;
    instr.funct7 = (raw >> 25) & 0x7F;
    instr.rd = (raw >> 7) & 0x1F;
    instr.rs1 = (raw >> 15) & 0x1F;
    instr.rs2 = (raw >> 20) & 0x1F;

    switch (opcode_bits) {
        case 0x37:  // LUI
            instr.type = INSTR_U;
            instr.opcode = OP_LUI;
            instr.imm = sign_extend((raw >> 12) & 0xFFFFF, 20);
            break;

        case 0x17:  // AUIPC
            instr.type = INSTR_U;
            instr.opcode = OP_AUIPC;
            instr.imm = sign_extend((raw >> 12) & 0xFFFFF, 20);
            break;

        case 0x6F:  // JAL
            instr.type = INSTR_J;
            instr.opcode = OP_JAL;
            {
                uint32_t imm20 = (raw >> 31) & 1;
                uint32_t imm10_1 = (raw >> 21) & 0x3FF;
                uint32_t imm11 = (raw >> 20) & 1;
                uint32_t imm19_12 = (raw >> 12) & 0xFF;
                uint32_t imm_raw = (imm20 << 20) | (imm19_12 << 12) | (imm11 << 11) | (imm10_1 << 1);
                instr.imm = sign_extend(imm_raw, 21);
            }
            break;

        case 0x67:  // JALR
            instr.type = INSTR_I;
            instr.opcode = OP_JALR;
            instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
            break;

        case 0x63:  // Branch
            instr.type = INSTR_B;
            {
                uint32_t imm12 = (raw >> 31) & 1;
                uint32_t imm10_5 = (raw >> 25) & 0x3F;
                uint32_t imm4_1 = (raw >> 8) & 0xF;
                uint32_t imm11 = (raw >> 7) & 1;
                uint32_t imm_raw = (imm12 << 12) | (imm11 << 11) | (imm10_5 << 5) | (imm4_1 << 1);
                instr.imm = sign_extend(imm_raw, 13);
            }

            switch (instr.funct3) {
                case 0x0: instr.opcode = OP_BEQ; break;
                case 0x1: instr.opcode = OP_BNE; break;
                case 0x4: instr.opcode = OP_BLT; break;
                case 0x5: instr.opcode = OP_BGE; break;
                case 0x6: instr.opcode = OP_BLTU; break;
                case 0x7: instr.opcode = OP_BGEU; break;
                default: instr.opcode = OP_UNKNOWN; break;
            }
            break;

        case 0x03:  // Load
            instr.type = INSTR_I;
            instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
            switch (instr.funct3) {
                case 0x0: instr.opcode = OP_LB; break;
                case 0x1: instr.opcode = OP_LH; break;
                case 0x2: instr.opcode = OP_LW; break;
                case 0x4: instr.opcode = OP_LBU; break;
                case 0x5: instr.opcode = OP_LHU; break;
                default: instr.opcode = OP_UNKNOWN; break;
            }
            break;

        case 0x23:  // Store
            instr.type = INSTR_S;
            {
                uint32_t imm11_5 = (raw >> 25) & 0x7F;
                uint32_t imm4_0 = (raw >> 7) & 0x1F;
                uint32_t imm_raw = (imm11_5 << 5) | imm4_0;
                instr.imm = sign_extend(imm_raw, 12);
            }
            switch (instr.funct3) {
                case 0x0: instr.opcode = OP_SB; break;
                case 0x1: instr.opcode = OP_SH; break;
                case 0x2: instr.opcode = OP_SW; break;
                default: instr.opcode = OP_UNKNOWN; break;
            }
            break;

        case 0x13:  // Arithmetic Immediate and Shifts
            instr.type = INSTR_I;
            switch (instr.funct3) {
                case 0x0:  // ADDI
                    instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
                    instr.opcode = OP_ADDI;
                    break;
                case 0x1:  // SLLI
                    instr.imm = (raw >> 20) & 0x1F;
                    instr.opcode = OP_SLLI;
                    break;
                case 0x2:  // SLTI
                    instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
                    instr.opcode = OP_SLTI;
                    break;
                case 0x3:  // SLTIU
                    instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
                    instr.opcode = OP_SLTIU;
                    break;
                case 0x4:  // XORI
                    instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
                    instr.opcode = OP_XORI;
                    break;
                case 0x5:  // SRLI or SRAI
                    instr.imm = (raw >> 20) & 0x1F;
                    if (instr.funct7 == 0x00) {
                        instr.opcode = OP_SRLI;
                    } else if (instr.funct7 == 0x20) {
                        instr.opcode = OP_SRAI;
                    }
                    break;
                case 0x6:  // ORI
                    instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
                    instr.opcode = OP_ORI;
                    break;
                case 0x7:  // ANDI
                    instr.imm = sign_extend((raw >> 20) & 0xFFF, 12);
                    instr.opcode = OP_ANDI;
                    break;
                default:
                    instr.opcode = OP_UNKNOWN;
                    break;
            }
            break;

        case 0x33:  // Arithmetic Register
            instr.type = INSTR_R;
            switch (instr.funct3) {
                case 0x0:
                    instr.opcode = (instr.funct7 == 0x00) ? OP_ADD : OP_SUB;
                    break;
                case 0x1:
                    instr.opcode = OP_SLL;
                    break;
                case 0x2:
                    instr.opcode = OP_SLT;
                    break;
                case 0x3:
                    instr.opcode = OP_SLTU;
                    break;
                case 0x4:
                    instr.opcode = OP_XOR;
                    break;
                case 0x5:
                    instr.opcode = (instr.funct7 == 0x00) ? OP_SRL : OP_SRA;
                    break;
                case 0x6:
                    instr.opcode = OP_OR;
                    break;
                case 0x7:
                    instr.opcode = OP_AND;
                    break;
                default:
                    instr.opcode = OP_UNKNOWN;
                    break;
            }
            break;

        case 0x73:  // System
            instr.type = INSTR_I;
            if (instr.funct3 == 0x0 && instr.rd == 0 && instr.rs1 == 0) {
                if ((raw >> 20) == 0x000) {
                    instr.opcode = OP_ECALL;
                }
            }
            break;

        default:
            instr.opcode = OP_UNKNOWN;
            break;
    }

    return instr;
}
