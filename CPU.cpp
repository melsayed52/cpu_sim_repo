// CPU.cpp
// Implementation of the CPU class.  The CPU orchestrates the
// interaction between the instruction memory, register file, data
// memory and the controllers.  Each call to step() processes one
// instruction and updates the program counter accordingly.

#include "CPU.h"

#include <iostream>
#include <cstdint>

CPU::CPU() : PC(0), finished(false) {
    // Components are default constructed
}

void CPU::loadProgram(const std::string& filename) {
    instMem.loadFromFile(filename);
    PC = 0;
    finished = false;
}

bool CPU::isFinished() const {
    return finished;
}

int32_t CPU::getRegister(int idx) const {
    return regFile.read(static_cast<uint8_t>(idx));
}

void CPU::run() {
    while (!finished) {
        step();
    }
}

bool CPU::step() {
    // Fetch the instruction word.  The PC is an instruction index.
    uint32_t instr = instMem.fetch(static_cast<uint32_t>(PC));
    // If the instruction word is zero, terminate (assignment spec).
    if (instr == 0) {
        finished = true;
        return false;
    }
    // Decode common fields
    uint8_t opcode = static_cast<uint8_t>(instr & 0x7F);
    uint8_t rd     = static_cast<uint8_t>((instr >> 7)  & 0x1F);
    uint8_t funct3 = static_cast<uint8_t>((instr >> 12) & 0x07);
    uint8_t rs1    = static_cast<uint8_t>((instr >> 15) & 0x1F);
    uint8_t rs2    = static_cast<uint8_t>((instr >> 20) & 0x1F);
    uint8_t funct7 = static_cast<uint8_t>((instr >> 25) & 0x7F);

    // Generate high level control signals based solely on opcode
    ControlSignals ctrl = controller.generate(opcode);

    // Extract immediates for various formats
    int32_t imm_i = 0;
    int32_t imm_s = 0;
    int32_t imm_b = 0;
    int32_t imm_u = 0;
    switch (opcode) {
    case 0x13: // I‑type arithmetic
    case 0x03: // loads
    case 0x67: // JALR
        // Sign extend 12‑bit immediate
        imm_i = static_cast<int32_t>(instr) >> 20;
        break;
    case 0x23: { // S‑type stores
        int32_t imm11_5 = static_cast<int32_t>((instr >> 25) & 0x7F);
        int32_t imm4_0  = static_cast<int32_t>((instr >> 7)  & 0x1F);
        int32_t combined = (imm11_5 << 5) | imm4_0;
        // sign extend 12 bits
        if (combined & 0x800) {
            imm_s = combined | 0xFFFFF000;
        } else {
            imm_s = combined;
        }
        break;
    }
    case 0x63: { // B‑type branches
        int32_t imm12   = static_cast<int32_t>((instr >> 31) & 0x1);
        int32_t imm10_5 = static_cast<int32_t>((instr >> 25) & 0x3F);
        int32_t imm4_1  = static_cast<int32_t>((instr >> 8)  & 0x0F);
        int32_t imm11   = static_cast<int32_t>((instr >> 7)  & 0x1);
        int32_t combined = (imm12 << 12) | (imm11 << 11) | (imm10_5 << 5) | (imm4_1 << 1);
        // sign extend 13 bits
        if (combined & 0x1000) {
            imm_b = combined | 0xFFFFE000;
        } else {
            imm_b = combined;
        }
        break;
    }
    case 0x37: { // U‑type (LUI)
        // immediate occupies bits 31:12; lower 12 bits are zero
        imm_u = static_cast<int32_t>(instr & 0xFFFFF000);
        break;
    }
    default:
        // other types need no immediates
        break;
    }

    // Read register operands
    int32_t val_rs1 = regFile.read(rs1);
    int32_t val_rs2 = regFile.read(rs2);

    // Determine the immediate to use if ALUSrc is asserted
    int32_t selectedImm = 0;
    if (ctrl.isLUI) {
        selectedImm = imm_u;
    } else {
        // For S and B types use their dedicated immediates
        if (opcode == 0x23) {
            selectedImm = imm_s;
        } else if (opcode == 0x63) {
            selectedImm = imm_b;
        } else {
            selectedImm = imm_i;
        }
    }

    // Choose the second ALU operand based on ALUSrc
    int32_t aluSrcB = ctrl.ALUSrc ? selectedImm : val_rs2;

    // Use the ALU control to determine the specific operation
    ALUOpCode aluOp = aluController.getALUOperation(ctrl.ALUOp, funct3, funct7);
    int32_t aluResult = 0;
    switch (aluOp) {
    case ALU_ADD:
        aluResult = val_rs1 + aluSrcB;
        break;
    case ALU_SUB:
        aluResult = val_rs1 - aluSrcB;
        break;
    case ALU_OR:
        aluResult = val_rs1 | aluSrcB;
        break;
    case ALU_AND:
        aluResult = val_rs1 & aluSrcB;
        break;
    case ALU_SRA:
        // Only lower 5 bits of shift amount are used in RISC‑V
        aluResult = val_rs1 >> (aluSrcB & 0x1F);
        break;
    case ALU_SLTU:
        aluResult = ((uint32_t)val_rs1 < (uint32_t)aluSrcB) ? 1 : 0;
        break;
    case ALU_NOP:
    default:
        aluResult = 0;
        break;
    }

    // Decide whether a branch is taken (only BNE is implemented)
    bool branchTaken = false;
    if (ctrl.Branch) {
        // BNE uses funct3 = 001
        if (funct3 == 0x1) {
            branchTaken = (val_rs1 != val_rs2);
        }
        // other branch types would be handled here
    }

    // Compute write‑back data
    int32_t writeData = 0;
    if (ctrl.isLUI) {
        // LUI writes the upper immediate shifted left 12 bits
        writeData = imm_u;
    } else if (ctrl.MemToReg) {
        // load from data memory
        uint32_t addr = static_cast<uint32_t>(aluResult);
        switch (funct3) {
        case 0x4: { // LBU
            uint8_t b = dataMem.readByte(addr);
            writeData = static_cast<int32_t>(static_cast<uint32_t>(b));
            break;
        }
        case 0x2: { // LW
            int32_t w = dataMem.readWord(addr);
            writeData = w;
            break;
        }
        default:
            // Unsupported load type; write zero
            writeData = 0;
            break;
        }
    } else {
        if (ctrl.Jump) {
            // JALR writes the return address = PC_byte + 4
            writeData = (PC * 4) + 4;
        } else {
            // For R/I type operations write the ALU result
            writeData = aluResult;
        }
    }

    // Write result back to register file if enabled
    if (ctrl.RegWrite) {
        regFile.write(rd, writeData);
    }

    // Perform memory stores if necessary
    if (ctrl.MemWrite) {
        uint32_t addr = static_cast<uint32_t>(aluResult);
        // value to store is in rs2
        switch (funct3) {
        case 0x1: { // SH
            uint16_t half = static_cast<uint16_t>(val_rs2 & 0xFFFF);
            dataMem.writeHalf(addr, half);
            break;
        }
        case 0x2: { // SW
            dataMem.writeWord(addr, val_rs2);
            break;
        }
        default:
            // Unsupported store; do nothing
            break;
        }
    }

    // Compute next PC.  Start with sequential execution.
    int32_t nextPC = PC + 1;
    if (ctrl.Jump) {
        // JALR: target address is (rs1 + imm_i) & ~1; compute PC index
        int32_t targetAddr = (val_rs1 + imm_i) & ~1;
        nextPC = targetAddr / 4;
    } else if (branchTaken) {
        // Branch target: PC + imm_b/4
        // Since imm_b is byte offset, dividing by 4 yields instruction offset
        nextPC = PC + (imm_b / 4);
    }

    // Update PC
    PC = nextPC;

    return true;
}