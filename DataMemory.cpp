// DataMemory.cpp
// Implementation of the DataMemory class.  See DataMemory.h for
// details.

#include "DataMemory.h"

DataMemory::DataMemory() {
    mem.fill(0);
}

uint8_t DataMemory::readByte(uint32_t address) const {
    if (address < MEM_SIZE) {
        return mem[address];
    }
    return 0;
}

uint16_t DataMemory::readHalf(uint32_t address) const {
    uint16_t b0 = 0;
    uint16_t b1 = 0;
    if (address < MEM_SIZE) b0 = mem[address];
    if (address + 1 < MEM_SIZE) b1 = mem[address + 1];
    return static_cast<uint16_t>(b0 | (b1 << 8));
}

int32_t DataMemory::readWord(uint32_t address) const {
    uint32_t b0 = 0, b1 = 0, b2 = 0, b3 = 0;
    if (address < MEM_SIZE) b0 = mem[address];
    if (address + 1 < MEM_SIZE) b1 = mem[address + 1];
    if (address + 2 < MEM_SIZE) b2 = mem[address + 2];
    if (address + 3 < MEM_SIZE) b3 = mem[address + 3];
    return static_cast<int32_t>(b0 | (b1 << 8) | (b2 << 16) | (b3 << 24));
}

void DataMemory::writeByte(uint32_t address, uint8_t value) {
    if (address < MEM_SIZE) {
        mem[address] = value;
    }
}

void DataMemory::writeHalf(uint32_t address, uint16_t value) {
    if (address < MEM_SIZE) {
        mem[address] = static_cast<uint8_t>(value & 0xFF);
    }
    if (address + 1 < MEM_SIZE) {
        mem[address + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
}

void DataMemory::writeWord(uint32_t address, int32_t value) {
    if (address < MEM_SIZE) {
        mem[address] = static_cast<uint8_t>(value & 0xFF);
    }
    if (address + 1 < MEM_SIZE) {
        mem[address + 1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    }
    if (address + 2 < MEM_SIZE) {
        mem[address + 2] = static_cast<uint8_t>((value >> 16) & 0xFF);
    }
    if (address + 3 < MEM_SIZE) {
        mem[address + 3] = static_cast<uint8_t>((value >> 24) & 0xFF);
    }
}