#pragma once
#include "driver_com.h"
#include "SDK/SDK.h"

bool WriteFloat(uintptr_t address, float value) {

    unsigned char buffer[sizeof(float)];
    std::memcpy(buffer, &value, sizeof(float));

    void* unmanagedPointer = std::malloc(sizeof(float));
    if (!unmanagedPointer)
        return false;

    std::memcpy(unmanagedPointer, buffer, sizeof(float));

    bool result = comDriver::WriteMemory(address, reinterpret_cast<uint64_t>(unmanagedPointer), sizeof(float));

    std::free(unmanagedPointer);
    return result;
}

uint64_t ReadULong(uint64_t address)
{
    uint64_t value = 0;

    if (!comDriver::ReadMemory(address, reinterpret_cast<ULONGLONG>(&value), sizeof(value)))
    {
        std::cerr << "[-] Failed to read ulong at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadULong: DeviceIoControl failed");
    }

    return value;
}