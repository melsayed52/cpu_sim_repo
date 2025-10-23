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
    // =========================
    // 1) FETCH
    // =========================
    uint32_t inst = instMem.fetch(static_cast<uint32_t>(PC)); // PC is INSTRUCTION index
    if (inst == 0) {                 // all-zero instruction => halt (per spec)
        finished = true;
#ifdef DEBUG
        std::cerr << "[HALT] fetched 0 @ PC=" << PC << "\n";
#endif
        return false;
    }

    // =========================
    // 2) DECODE
    // =========================
    uint8_t opcode = static_cast<uint8_t>(inst & 0x7F);
    uint8_t rd     = static_cast<uint8_t>((inst >> 7)  & 0x1F);
    uint8_t funct3 = static_cast<uint8_t>((inst >> 12) & 0x07);
    uint8_t rs1    = static_cast<uint8_t>((inst >> 15) & 0x1F);
    uint8_t rs2    = static_cast<uint8_t>((inst >> 20) & 0x1F);
    uint8_t funct7 = static_cast<uint8_t>((inst >> 25) & 0x7F);

#ifdef DEBUG
    std::cerr << std::hex
      << "[DECODE] PC=" << PC << " inst=0x" << inst
      << " opcode=0x" << (int)opcode
      << " rd=" << std::dec << (int)rd
      << " rs1=" << (int)rs1
      << " rs2=" << (int)rs2
      << " f3=" << (int)funct3
      << " f7=0x" << std::hex << (int)funct7
      << std::dec << "\n";
#endif

    // Main controller (opcode-only)
    ControlSignals ctrl = controller.generate(opcode);

#ifdef DEBUG
    std::cerr << "[CTRL] RegWrite=" << ctrl.RegWrite
              << " ALUSrc=" << ctrl.ALUSrc
              << " MemRead=" << ctrl.MemRead
              << " MemWrite=" << ctrl.MemWrite
              << " MemToReg=" << ctrl.MemToReg
              << " Branch=" << ctrl.Branch
              << " Jump=" << ctrl.Jump
              << " LUI=" << ctrl.isLUI
              << " ALUOp=" << ctrl.ALUOp << "\n";
#endif

    // =========================
    // 3) IMMEDIATES
    // =========================
    int32_t imm_i = 0, imm_s = 0, imm_b = 0, imm_u = 0;
    switch (opcode) {
      case 0x13: // OP-IMM (ADDI, ORI, SLTIU)
      case 0x03: // LOAD (LBU, LW)
      case 0x67: // JALR
        imm_i = static_cast<int32_t>(static_cast<int32_t>(inst) >> 20); // sign-extend 12 bits
        break;
      case 0x23: { // STORE (SH, SW)
        int32_t imm11_5 = static_cast<int32_t>((inst >> 25) & 0x7F);
        int32_t imm4_0  = static_cast<int32_t>((inst >> 7)  & 0x1F);
        int32_t combined = (imm11_5 << 5) | imm4_0;
        imm_s = (combined & 0x800) ? (combined | 0xFFFFF000) : combined; // sign-extend 12
        break;
      }
      case 0x63: { // BRANCH (BNE)
        // imm[12|10:5|4:1|11] << 1
        int32_t imm12   = (inst >> 31) & 0x1;
        int32_t imm10_5 = (inst >> 25) & 0x3F;
        int32_t imm4_1  = (inst >> 8)  & 0x0F;
        int32_t imm11   = (inst >> 7)  & 0x1;
        int32_t combined = (imm12 << 12) | (imm11 << 11) | (imm10_5 << 5) | (imm4_1 << 1);
        imm_b = (combined & 0x1000) ? (combined | 0xFFFFE000) : combined; // sign-extend 13
        break;
      }
      case 0x37: { // LUI (U-type)
        imm_u = static_cast<int32_t>(inst & 0xFFFFF000); // bits 31:12 kept, low 12 = 0
        break;
      }
      default:
        break;
    }

    // =========================
    // 4) REGISTER READS
    // =========================
    int32_t val_rs1 = regFile.read(rs1);
    int32_t val_rs2 = regFile.read(rs2);

#ifdef DEBUG
    std::cerr << "[RF] x" << (int)rs1 << "=" << val_rs1
              << " x" << (int)rs2 << "=" << val_rs2 << "\n";
#endif

    // Choose immediate when ALUSrc is set
    int32_t selectedImm = 0;
    if (ctrl.isLUI) {
        selectedImm = imm_u;
    } else if (opcode == 0x23) {
        selectedImm = imm_s;
    } else if (opcode == 0x63) {
        selectedImm = imm_b;
    } else {
        selectedImm = imm_i;
    }

    int32_t aluSrcB = ctrl.ALUSrc ? selectedImm : val_rs2;

    // =========================
    // 5) ALU CONTROL + EXECUTE
    // =========================
    ALUOpCode aluOp = aluController.getALUOperation(ctrl.ALUOp, funct3, funct7);
    int32_t aluResult = 0;
    switch (aluOp) {
      case ALU_ADD:  aluResult = val_rs1 + aluSrcB; break;
      case ALU_SUB:  aluResult = val_rs1 - aluSrcB; break;
      case ALU_OR:   aluResult = val_rs1 | aluSrcB; break;
      case ALU_AND:  aluResult = val_rs1 & aluSrcB; break;
      case ALU_SRA:  aluResult = static_cast<int32_t>(val_rs1) >> (aluSrcB & 0x1F); break; // arithmetic
      case ALU_SLTU: aluResult = (static_cast<uint32_t>(val_rs1) < static_cast<uint32_t>(aluSrcB)) ? 1 : 0; break;
      default:       aluResult = 0; break;
    }

#ifdef DEBUG
    std::cerr << "[ALU] op=" << (int)aluOp << " A=" << val_rs1 << " B=" << aluSrcB
              << " -> " << aluResult << "\n";
#endif

    // =========================
    // 6) BRANCH DECISION (BNE)
    // =========================
    bool branchTaken = false;
    if (ctrl.Branch && funct3 == 0x1) { // BNE funct3 = 001
        branchTaken = (val_rs1 != val_rs2);
    }

#ifdef DEBUG
    if (ctrl.Branch) std::cerr << "[BRANCH] BNE? " << (branchTaken ? "TAKEN" : "not taken") << "\n";
#endif

    // =========================
    // 7) MEMORY (LOAD/STORE)
    // =========================
    int32_t writeData = 0;

    if (ctrl.MemWrite) {
        uint32_t addr = static_cast<uint32_t>(aluResult); // base+imm
        switch (funct3) {
          case 0x1: { // SH
            uint16_t half = static_cast<uint16_t>(val_rs2 & 0xFFFF);
            dataMem.writeHalf(addr, half);
#ifdef DEBUG
            std::cerr << "[MEM] SH addr=0x" << std::hex << addr << " val=0x" << half << std::dec << "\n";
#endif
            break;
          }
          case 0x2: { // SW
            dataMem.writeWord(addr, val_rs2);
#ifdef DEBUG
            std::cerr << "[MEM] SW addr=0x" << std::hex << addr << " val=0x" << val_rs2 << std::dec << "\n";
#endif
            break;
          }
          default: /* ignore unsupported store */ break;
        }
    }

    if (ctrl.MemRead && ctrl.MemToReg) {
        uint32_t addr = static_cast<uint32_t>(aluResult);
        switch (funct3) {
          case 0x4: { // LBU
            uint8_t b = dataMem.readByte(addr);
            writeData = static_cast<int32_t>(static_cast<uint32_t>(b)); // zero-extend
#ifdef DEBUG
            std::cerr << "[MEM] LBU addr=0x" << std::hex << addr << " -> " << std::dec << writeData << "\n";
#endif
            break;
          }
          case 0x2: { // LW
            int32_t w = dataMem.readWord(addr);
            writeData = w;
#ifdef DEBUG
            std::cerr << "[MEM] LW addr=0x" << std::hex << addr << " -> " << std::dec << writeData << "\n";
#endif
            break;
          }
          default:
            writeData = 0; // unsupported load
            break;
        }
    } else {
        if (ctrl.isLUI) {
            writeData = imm_u; // upper immediate already aligned
        } else if (ctrl.Jump) {
            // JALR writes return address: (PC_bytes + 4)
            writeData = (PC * 4) + 4;
        } else {
            writeData = aluResult;
        }
    }

    // =========================
    // 8) WRITE-BACK
    // =========================
    if (ctrl.RegWrite) {
        regFile.write(rd, writeData); // x0 is ignored inside RegisterFile::write
#ifdef DEBUG
        std::cerr << "[WB] x" << (int)rd << " := " << writeData << "\n";
#endif
    }

    // =========================
    // 9) NEXT PC (BYTES FIRST!)
    // =========================
    int32_t nextPC = PC + 1; // default: sequential (instruction index)
    if (ctrl.Jump) {
        // JALR: target = (rs1 + imm_i) & ~1  (in bytes)
        int32_t targetBytes = (val_rs1 + imm_i) & ~1;
        nextPC = targetBytes / 4;
#ifdef DEBUG
        std::cerr << "[PC] JALR targetBytes=0x" << std::hex << targetBytes << std::dec
                  << " -> nextPC=" << nextPC << "\n";
#endif
    } else if (branchTaken) {
        // Compute in BYTES to avoid losing 2-byte alignment; then convert to instruction index.
        int32_t currPCbytes = static_cast<int32_t>(PC) * 4;
        int32_t targetBytes = currPCbytes + imm_b;
        nextPC = targetBytes / 4;
#ifdef DEBUG
        std::cerr << "[PC] BRANCH targetBytes=0x" << std::hex << targetBytes << std::dec
                  << " -> nextPC=" << nextPC << "\n";
#endif
    }

#ifdef DEBUG
    std::cerr << "[PC] curr=" << PC << " next=" << nextPC << "\n";
#endif
    PC = nextPC;

    return true;
}
