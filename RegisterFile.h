// RegisterFile.h
// Defines a simple 32‑entry register file.  Register x0 is hardwired
// to zero in accordance with the RISC‑V specification; writes to x0
// are ignored.  Each entry stores a 32‑bit signed integer.

#pragma once

#include <cstdint>
#include <array>

class RegisterFile {
private:
    std::array<int32_t, 32> regs;
public:
    RegisterFile();
    // Read the value of register idx.  Reading x0 always returns 0.
    int32_t read(uint8_t idx) const;
    // Write value into register idx.  Writes to x0 are ignored.
    void write(uint8_t idx, int32_t value);
};