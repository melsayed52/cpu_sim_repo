// RegisterFile.cpp
// Implementation of a 32‑entry register file.  See RegisterFile.h for
// details.

#include "RegisterFile.h"

RegisterFile::RegisterFile() {
    regs.fill(0);
}

int32_t RegisterFile::read(uint8_t idx) const {
    if (idx == 0) return 0;
    return regs[idx];
}

void RegisterFile::write(uint8_t idx, int32_t value) {
    if (idx == 0) return; // x0 is constant zero
    regs[idx] = value;
}