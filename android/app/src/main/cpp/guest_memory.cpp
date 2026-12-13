
#include "guest_memory.h"

GuestMemory::GuestMemory(size_t size)
    : memory(size, 0) {
}

bool GuestMemory::isValid(
    uint32_t address,
    size_t length
) const {
    return address <= memory.size() &&
           length <= memory.size() - address;
}

bool GuestMemory::read8(
    uint32_t address,
    uint8_t& value
) const {
    if (!isValid(address, 1)) {
        return false;
    }

    value = memory[address];
    return true;
}

bool GuestMemory::write8(
    uint32_t address,
    uint8_t value
) {
    if (!isValid(address, 1)) {
        return false;
    }

    memory[address] = value;
    return true;
}

bool GuestMemory::read32(
    uint32_t address,
    uint32_t& value
) const {
    if (!isValid(address, 4)) {
        return false;
    }

    value =
        (static_cast<uint32_t>(memory[address]) << 24) |
        (static_cast<uint32_t>(memory[address + 1]) << 16) |
        (static_cast<uint32_t>(memory[address + 2]) << 8) |
        static_cast<uint32_t>(memory[address + 3]);

    return true;
}

bool GuestMemory::write32(
    uint32_t address,
    uint32_t value
) {
    if (!isValid(address, 4)) {
        return false;
    }

    memory[address] = static_cast<uint8_t>(value >> 24);
    memory[address + 1] = static_cast<uint8_t>(value >> 16);
    memory[address + 2] = static_cast<uint8_t>(value >> 8);
    memory[address + 3] = static_cast<uint8_t>(value);

    return true;
}

size_t GuestMemory::getSize() const {
    return memory.size();
}
