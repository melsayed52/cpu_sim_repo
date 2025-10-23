// DataMemory.cpp
// Implementation of the DataMemory class.  See DataMemory.h for
// details.

#include "DataMemory.h"
#include <cstdint>

DataMemory::DataMemory() {
    mem.fill(0);
}

uint8_t DataMemory::readByte(uint32_t address) const {
    std::size_t a = static_cast<std::size_t>(address) & (MEM_SIZE - 1);
    return mem[a];
}

void DataMemory::writeByte(uint32_t address, uint8_t value) {
    std::size_t a = static_cast<std::size_t>(address) & (MEM_SIZE - 1);
    mem[a] = value;
}

uint16_t DataMemory::readHalf(uint32_t address) const {
    std::size_t a0 = static_cast<std::size_t>(address) & (MEM_SIZE - 1);
    std::size_t a1 = (a0 + 1) & (MEM_SIZE - 1);
    uint16_t b0 = mem[a0];
    uint16_t b1 = mem[a1];
    return static_cast<uint16_t>((b1 << 8) | b0);
}

void DataMemory::writeHalf(uint32_t address, uint16_t value) {
    std::size_t a0 = static_cast<std::size_t>(address) & (MEM_SIZE - 1);
    std::size_t a1 = (a0 + 1) & (MEM_SIZE - 1);
    mem[a0] = static_cast<uint8_t>(value & 0xFF);
    mem[a1] = static_cast<uint8_t>((value >> 8) & 0xFF);
}

int32_t DataMemory::readWord(uint32_t address) const {
    std::size_t a0 = static_cast<std::size_t>(address) & (MEM_SIZE - 1);
    std::size_t a1 = (a0 + 1) & (MEM_SIZE - 1);
    std::size_t a2 = (a0 + 2) & (MEM_SIZE - 1);
    std::size_t a3 = (a0 + 3) & (MEM_SIZE - 1);
    uint32_t b0 = mem[a0];
    uint32_t b1 = mem[a1];
    uint32_t b2 = mem[a2];
    uint32_t b3 = mem[a3];
    uint32_t u = (b0) | (b1 << 8) | (b2 << 16) | (b3 << 24);
    return static_cast<int32_t>(u);
}

void DataMemory::writeWord(uint32_t address, int32_t value) {
    uint32_t u = static_cast<uint32_t>(value);
    std::size_t a0 = static_cast<std::size_t>(address) & (MEM_SIZE - 1);
    std::size_t a1 = (a0 + 1) & (MEM_SIZE - 1);
    std::size_t a2 = (a0 + 2) & (MEM_SIZE - 1);
    std::size_t a3 = (a0 + 3) & (MEM_SIZE - 1);
    mem[a0] = static_cast<uint8_t>((u >> 0) & 0xFF);
    mem[a1] = static_cast<uint8_t>((u >> 8) & 0xFF);
    mem[a2] = static_cast<uint8_t>((u >> 16) & 0xFF);
    mem[a3] = static_cast<uint8_t>((u >> 24) & 0xFF);
}