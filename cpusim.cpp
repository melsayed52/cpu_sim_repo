// cpusim.cpp
// Entry point for the RISC‑V CPU simulator.  This program accepts
// exactly one argument: the path to a text file containing the
// program bytes (two hex characters per line, little‑endian order).
// It instantiates a CPU, loads the program, runs it to completion
// and finally prints the contents of registers a0 and a1 in the
// required format.

#include "CPU.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    // Ensure a filename was provided
    if (argc < 2) {
        return 0;
    }
    std::string filename = argv[1];
    CPU cpu;
    cpu.loadProgram(filename);
#ifdef DEBUG
    std::cerr << "[DEBUG] Program loaded successfully.\n";
#endif
    cpu.run();
    int32_t a0 = cpu.getRegister(10);
    int32_t a1 = cpu.getRegister(11);
    // Print results in exactly the specified format (no spaces)
    std::cout << "(" << a0 << "," << a1 << ")" << std::endl;
    return 0;
}