// Controller.cpp
// Implementation of the Controller class which maps opcodes to
// datapath control signals.  See Controller.h for details.

#include "Controller.h"

ControlSignals Controller::generate(uint8_t opcode) const {
    ControlSignals ctrl{}; // initialise all signals to false/zero
    switch (opcode) {
    case 0x37: // LUI (load upper immediate)
        ctrl.RegWrite = true;
        ctrl.ALUSrc   = true;     // although ALU isn’t used, this selects the immediate
        ctrl.MemToReg = false;
        ctrl.MemRead  = false;
        ctrl.MemWrite = false;
        ctrl.Branch   = false;
        ctrl.Jump     = false;
        ctrl.ALUOp    = 0;        // any value; will be ignored because isLUI is set
        ctrl.isLUI    = true;
        break;
    case 0x63: // B‑type branch instructions (only BNE in this assignment)
        ctrl.RegWrite = false;
        ctrl.ALUSrc   = false;    // compare two registers
        ctrl.MemToReg = false;
        ctrl.MemRead  = false;
        ctrl.MemWrite = false;
        ctrl.Branch   = true;
        ctrl.Jump     = false;
        ctrl.ALUOp    = 1;        // ALU performs a subtraction for branch
        ctrl.isLUI    = false;
        break;
    case 0x67: // JALR (jump‑and‑link register)
        ctrl.RegWrite = true;     // write return address
        ctrl.ALUSrc   = true;     // immediate added to rs1 to form target
        ctrl.MemToReg = false;
        ctrl.MemRead  = false;
        ctrl.MemWrite = false;
        ctrl.Branch   = false;
        ctrl.Jump     = true;
        ctrl.ALUOp    = 0;        // ALU adds rs1 + immediate for address calculation
        ctrl.isLUI    = false;
        break;
    case 0x03: // loads (LBU, LW)
        ctrl.RegWrite = true;
        ctrl.ALUSrc   = true;     // address = rs1 + imm
        ctrl.MemToReg = true;     // write data comes from memory
        ctrl.MemRead  = true;
        ctrl.MemWrite = false;
        ctrl.Branch   = false;
        ctrl.Jump     = false;
        ctrl.ALUOp    = 0;
        ctrl.isLUI    = false;
        break;
    case 0x23: // stores (SH, SW)
        ctrl.RegWrite = false;
        ctrl.ALUSrc   = true;     // address = rs1 + imm
        ctrl.MemToReg = false;
        ctrl.MemRead  = false;
        ctrl.MemWrite = true;
        ctrl.Branch   = false;
        ctrl.Jump     = false;
        ctrl.ALUOp    = 0;
        ctrl.isLUI    = false;
        break;
    case 0x13: // I‑type arithmetic (ADDI, ORI, SLTIU)
        ctrl.RegWrite = true;
        ctrl.ALUSrc   = true;     // second operand is immediate
        ctrl.MemToReg = false;
        ctrl.MemRead  = false;
        ctrl.MemWrite = false;
        ctrl.Branch   = false;
        ctrl.Jump     = false;
        ctrl.ALUOp    = 3;        // delegate operation to ALU controller
        ctrl.isLUI    = false;
        break;
    case 0x33: // R‑type (SUB, AND, SRA and other register operations)
        ctrl.RegWrite = true;
        ctrl.ALUSrc   = false;    // second operand is rs2
        ctrl.MemToReg = false;
        ctrl.MemRead  = false;
        ctrl.MemWrite = false;
        ctrl.Branch   = false;
        ctrl.Jump     = false;
        ctrl.ALUOp    = 2;        // ALU operation derived from funct fields
        ctrl.isLUI    = false;
        break;
    default:
        // Unknown opcode.  Leave all signals at default values.  When an
        // instruction with opcode zero (and value zero) is encountered the
        // CPU will terminate.  For unknown non‑zero instructions we
        // effectively do nothing.
        break;
    }
    return ctrl;
}