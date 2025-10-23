// DataMemory.h
// A byte‑addressable data memory of fixed size.  Memory holds 4096
// bytes and supports byte, half‑word and word reads and writes in
// little‑endian order.  Out‑of‑bounds accesses return zero or have
// no effect.

#pragma once

#include <cstdint>
#include <array>

class DataMemory {
private:
    static const std::size_t MEM_SIZE = 4096;
    std::array<uint8_t, MEM_SIZE> mem;
public:
    DataMemory();
    // Read a single byte from address.  Returns zero if address is
    // outside the valid range.
    uint8_t readByte(uint32_t address) const;
    // Read a 16‑bit little‑endian half word.  Returns zero on
    // out‑of‑bounds.
    uint16_t readHalf(uint32_t address) const;
    // Read a 32‑bit little‑endian word.  Returns zero on out‑of‑bounds.
    int32_t readWord(uint32_t address) const;
    // Write a byte to address.  Does nothing if address is out of range.
    void writeByte(uint32_t address, uint8_t value);
    // Write a 16‑bit half word in little‑endian order.  Writes are
    // ignored if any part falls outside the memory.
    void writeHalf(uint32_t address, uint16_t value);
    // Write a 32‑bit word in little‑endian order.  Writes are ignored
    // if any part falls outside the memory.
    void writeWord(uint32_t address, int32_t value);
};