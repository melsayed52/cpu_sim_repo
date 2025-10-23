// InstructionMemory.cpp
// Implementation of the InstructionMemory class.  See
// InstructionMemory.h for details.

#include "InstructionMemory.h"
#include <fstream>
#include <sstream>
#include <iostream>

InstructionMemory::InstructionMemory() : maxIndex(0) {
    mem.fill(0);
}

void InstructionMemory::loadFromFile(const std::string& filename) {
    std::ifstream infile(filename);
    if (!infile) {
        // Could not open file; leave memory empty
        maxIndex = 0;
        return;
    }
    std::string byteStr;
    int i = 0;
    while (infile >> byteStr) {
        // Trim whitespace; expect two hex chars per token
        if (byteStr.empty()) continue;
        // Convert hex string to numeric byte
        try {
            uint8_t value = static_cast<uint8_t>(std::stoul(byteStr, nullptr, 16));
            if (i < static_cast<int>(MEM_SIZE)) {
                mem[static_cast<std::size_t>(i)] = value;
            }
        } catch (...) {
            // Ignore malformed input
        }
        i++;
    }
    maxIndex = i / 4;
    
#ifdef DEBUG
    std::cerr << "[DEBUG] Loaded " << maxIndex << " instructions (" << maxIndex*4 << " bytes)" << std::endl;
    for (int k = 0; k < 16 && k < (int)mem.size(); ++k) {
        std::cerr << std::hex << "[DEBUG] mem[" << k << "]=" << (int)mem[k] << std::dec << std::endl;
    }
#endif

}

uint32_t InstructionMemory::fetch(uint32_t pc) const {
    uint32_t address = pc * 4;                   // PC counts instructions → convert to bytes
    if (address + 3 >= MEM_SIZE) {
        return 0;
    }
    uint32_t b0 = mem[address + 0];
    uint32_t b1 = mem[address + 1];
    uint32_t b2 = mem[address + 2];
    uint32_t b3 = mem[address + 3];
    uint32_t inst = (b0) | (b1 << 8) | (b2 << 16) | (b3 << 24);

#ifdef DEBUG
    std::cerr << std::hex
              << "[FETCH] PC=" << pc
              << " byteAddr=" << address
              << " bytes=" << (int)b0 << " " << (int)b1 << " " << (int)b2 << " " << (int)b3
              << " inst=0x" << inst
              << std::dec << "\n";
#endif
    return inst;
}

int InstructionMemory::getMaxIndex() const {
    return maxIndex;
}