// Controller.cpp
// Implementation of the Controller class which maps opcodes to
// datapath control signals.  See Controller.h for details.

#include "Controller.h"

ControlSignals Controller::generate(uint8_t opcode) const {
    ControlSignals c{}; // default all 0 / false

    switch (opcode) {
    case 0x33: // OP (R-type: SUB,SRA,AND)
        c.RegWrite = 1;
        c.ALUSrc   = 0;
        c.ALUOp    = 2;  // R-type (use funct3/7)
        break;

    case 0x13: // OP-IMM (ADDI, ORI, SLTIU)
        c.RegWrite = 1;
        c.ALUSrc   = 1;  // use imm_i
        c.ALUOp    = 3;  // I-type (use funct3/7 as needed)
        break;

    case 0x37: // LUI
        c.RegWrite = 1;
        c.ALUSrc   = 1;   // we route imm_u to write-back
        c.isLUI    = 1;   // your step() checks this
        c.ALUOp    = 0;   // don't care
        break;

    case 0x03: // LOAD (LBU/LW)
        c.RegWrite = 1;
        c.MemRead  = 1;
        c.MemToReg = 1;   // write back memory data
        c.ALUSrc   = 1;   // base + imm_i for address
        c.ALUOp    = 0;   // ADD for address calc
        break;

    case 0x23: // STORE (SH/SW)
        c.MemWrite = 1;
        c.ALUSrc   = 1;   // base + imm_s for address
        c.ALUOp    = 0;   // ADD for address calc
        break;

    case 0x63: // BRANCH (BNE only in spec)
        c.Branch   = 1;
        c.ALUSrc   = 0;   // compare rs1 vs rs2
        c.ALUOp    = 1;   // SUB/compare
        break;

    case 0x67: // JALR
        c.Jump     = 1;
        c.RegWrite = 1;   // rd=link (x1 in general), tests may use rd=x0
        c.ALUSrc   = 1;   // rs1 + imm_i
        c.ALUOp    = 0;   // ADD for target calc
        break;

    default:
        // unknown / 0 -> leave zeros (halt when fetch returns 0)
        break;
    }
    return c;
}