// Controller.h
// This file defines the Controller class responsible for generating
// high‑level control signals based on the opcode of an instruction.
// Each control signal corresponds to a wire in the datapath shown in
// a traditional single‑cycle RISC‑V processor.  The controller does
// not inspect the funct fields — those are delegated to the ALU
// controller.  See the assignment description for further details.

#pragma once

#include <cstdint>

// A collection of booleans and small integers that correspond to
// datapath control signals.  When adding new signals you can extend
// this structure; for the supported instructions the current fields
// are sufficient.  All fields default to zero/false when a
// ControlSignals instance is value‑initialised.
struct ControlSignals {
    bool RegWrite{false};   // write back to the register file
    bool MemRead{false};    // read from data memory
    bool MemWrite{false};   // write to data memory
    bool MemToReg{false};   // select memory output rather than ALU output
    bool ALUSrc{false};     // select immediate (true) or register (false) for ALU B operand
    bool Branch{false};     // true for conditional branch instructions
    bool Jump{false};       // true for JALR (jump‑and‑link) instructions
    int  ALUOp{0};          // encoded ALU operation category (used by ALU controller)
    bool isLUI{false};      // true when the instruction is LUI
};

// The Controller class decodes the opcode and produces a set of
// control signals.  It deliberately avoids inspecting funct3 or
// funct7, deferring those decisions to the ALU controller.  See the
// assignment pdf for the list of opcodes handled.
class Controller {
public:
    // Generate control signals given a 7‑bit opcode.  Unknown opcodes
    // produce all zeros, which will effectively halt the processor
    // once the instruction value itself is zero (as per assignment).
    ControlSignals generate(uint8_t opcode) const;
};