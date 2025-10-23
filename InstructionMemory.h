// InstructionMemory.h
// Defines a simple instruction memory for storing program bytes.  The
// program is loaded from a text file containing two hex digits per
// line, representing one byte.  Each instruction occupies 4 bytes
// stored in little‑endian order.  The class supports fetching a
// 32‑bit instruction by instruction index (PC value) and reports
// approximately how many instructions have been loaded.

#pragma once

#include <cstdint>
#include <array>
#include <string>

class InstructionMemory {
private:
    static const std::size_t MEM_SIZE = 4096;
    std::array<uint8_t, MEM_SIZE> mem;
    int maxIndex; // how many instruction words were loaded
public:
    InstructionMemory();
    // Load program bytes from a file.  Each line in the file should
    // contain exactly two hex characters (e.g., "37" or "0a").  Excess
    // bytes beyond the memory size are ignored.  This also updates
    // maxIndex to the number of 4‑byte words loaded.
    void loadFromFile(const std::string& filename);
    // Fetch the 32‑bit little‑endian word at instruction index pc.
    // Out‑of‑bounds fetches return zero.  The PC supplied here is an
    // instruction count (not a byte address).
    uint32_t fetch(uint32_t pc) const;
    // Return the maximum valid PC index (one past the last loaded
    // instruction).
    int getMaxIndex() const;
};