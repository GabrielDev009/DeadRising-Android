
#pragma once

#include <cstdint>
#include <cstddef>
#include <vector>

class GuestMemory {
public:
    explicit GuestMemory(size_t size);

    bool read8(uint32_t address, uint8_t& value) const;
    bool write8(uint32_t address, uint8_t value);

    bool read32(uint32_t address, uint32_t& value) const;
    bool write32(uint32_t address, uint32_t value);

    size_t getSize() const;

private:
    std::vector<uint8_t> memory;

    bool isValid(uint32_t address, size_t length) const;
};
