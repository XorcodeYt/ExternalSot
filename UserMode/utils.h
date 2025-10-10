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

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(unmanagedPointer),
        address,
        sizeof(float)
    );

    std::free(unmanagedPointer);
    return result;
}

uintptr_t ReadUIntPtr(uintptr_t address)
{
    uintptr_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read uintptr_t at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadUIntPtr: DeviceIoControl failed");
    }

    return value;
}

