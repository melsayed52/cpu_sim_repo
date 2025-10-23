// ALUControl.cpp
// Implementation of the ALU control unit.  The ALU control logic
// inspects the high‑level ALUOp produced by the main controller and
// the instruction's funct3/funct7 fields to determine the exact
// operation the ALU must perform.

#include "ALUControl.h"

ALUOpCode ALUControl::getALUOperation(int ALUOp, uint8_t funct3, uint8_t funct7) const {
    switch (ALUOp) {
    case 0:
        // ALUOp = 00: perform addition.  Used for loads, stores, ADDI
        // and JALR address calculation.  LUI uses its own path and will
        // ignore the ALU output.  Returning ADD here is harmless.
        return ALU_ADD;
    case 1:
        // ALUOp = 01: branch (BNE) uses subtraction to compare
        return ALU_SUB;
    case 2:
        // ALUOp = 10: R‑type instructions.  Examine funct3/funct7.
        switch (funct3) {
        case 0x0: // ADD/SUB
            if (funct7 == 0x20) {
                // funct7 = 0100000 indicates SUB
                return ALU_SUB;
            } else {
                return ALU_ADD;
            }
        case 0x7: // AND
            return ALU_AND;
        case 0x6: // OR (not used in this assignment but included for completeness)
            return ALU_OR;
        case 0x5: // SRL/SRA
            if (funct7 == 0x20) {
                return ALU_SRA;
            } else {
                // SRL (logical shift right) unsupported.  Fall through to NOP.
                return ALU_NOP;
            }
        default:
            return ALU_NOP;
        }
    case 3:
        // ALUOp = 11: I‑type arithmetic instructions (ADDI, ORI, SLTIU)
        switch (funct3) {
        case 0x0: // ADDI
            return ALU_ADD;
        case 0x6: // ORI
            return ALU_OR;
        case 0x3: // SLTIU
            return ALU_SLTU;
        case 0x5: // SRAI/SRLI (not used in assignment)
            if (funct7 == 0x20) {
                return ALU_SRA;
            } else {
                return ALU_NOP;
            }
        default:
            return ALU_NOP;
        }
    default:
        // Unknown ALUOp
        return ALU_NOP;
    }
}