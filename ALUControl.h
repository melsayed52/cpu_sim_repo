// ALUControl.h
// Defines the ALU control unit.  The ALU control unit receives the
// ALUOp field from the main controller along with the instruction's
// funct3 and funct7 fields.  It produces a 4‑bit operation code
// telling the ALU what operation to perform.  Operations supported
// include addition, subtraction, logical OR, logical AND, arithmetic
// shift right, and set‑less‑than unsigned.  A default NOP is also
// provided for completeness.

#pragma once

#include <cstdint>

// Encoded ALU operations.  The numeric values of the enum are
// arbitrary but consistent across the ALU controller and ALU.  If
// adding new operations, extend this enum accordingly.
enum ALUOpCode {
    ALU_ADD  = 0,
    ALU_SUB  = 1,
    ALU_OR   = 2,
    ALU_AND  = 3,
    ALU_SRA  = 4,
    ALU_SLTU = 5,
    ALU_NOP  = 15
};

class ALUControl {
public:
    // Given the main ALUOp code, funct3 and funct7, return the
    // specific ALU operation to perform.  This function encapsulates
    // the truth table mapping used in class.  If an unknown
    // combination is encountered, ALU_NOP is returned.
    ALUOpCode getALUOperation(int ALUOp, uint8_t funct3, uint8_t funct7) const;
};