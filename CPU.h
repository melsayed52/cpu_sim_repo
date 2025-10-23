// CPU.h
// Defines the CPU class which glues together the instruction
// memory, register file, data memory, main controller and ALU
// controller.  The CPU executes instructions one by one in a loop
// until it encounters a zero instruction (opcode zero) in the
// instruction memory.  After execution, the values of registers a0
// (x10) and a1 (x11) can be retrieved via getRegister().

#pragma once

#include <cstdint>
#include <string>

#include "InstructionMemory.h"
#include "DataMemory.h"
#include "RegisterFile.h"
#include "Controller.h"
#include "ALUControl.h"

class CPU {
private:
    InstructionMemory instMem;
    DataMemory       dataMem;
    RegisterFile     regFile;
    Controller       controller;
    ALUControl       aluController;
    int32_t          PC;       // Program counter as instruction index
    bool             finished; // termination flag
public:
    CPU();
    // Load a program from filename into instruction memory.  Data
    // memory is initialised to zero by its constructor.
    void loadProgram(const std::string& filename);
    // Execute instructions until termination.  This function simply
    // calls step() in a loop.
    void run();
    // Execute a single instruction.  Returns false if termination
    // condition was met (i.e., instruction value equals zero).
    bool step();
    // Returns true if the CPU has terminated.
    bool isFinished() const;
    // Read the value of register idx.  Useful after run() completes.
    int32_t getRegister(int idx) const;
};