#pragma once
#include "driver_com.h"
#include "SDK/SDK.h"
#include "features.h"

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

float ReadFloat(uintptr_t address)
{
    float value = 0.0f;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read float at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadFloat: DeviceIoControl failed");
    }

    return value;
}

DWORD GetProcessIdByName(const std::wstring& processName)
{
    DWORD pid = 0;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return 0;

    PROCESSENTRY32W pe;
    pe.dwSize = sizeof(pe);

    if (Process32FirstW(snap, &pe)) {
        do {
            if (_wcsicmp(pe.szExeFile, processName.c_str()) == 0) {
                pid = pe.th32ProcessID;
                break;
            }
        } while (Process32NextW(snap, &pe));
    }

    CloseHandle(snap);
    return pid;
}

void LogError(std::string message) {
    if (!features::enableDebugLogs) { return; }
    std::cerr << "[-] " << message << std::endl;
}

void Log(std::string message) {
	if (!features::enableDebugLogs) { return; }
    std::cerr << "[*] " << message << std::endl;
}

void LogSucces(std::string message) {
    if (!features::enableDebugLogs) { return; }
    std::cerr << "[+] " << message << std::endl;
}