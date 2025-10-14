#pragma once
#include "driver_com.h"

inline bool WriteFloat(uintptr_t address, float value) {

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

inline uintptr_t ReadUIntPtr(uintptr_t address)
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

inline float ReadFloat(uintptr_t address)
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

inline int ReadInt(uintptr_t address)
{
    int value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read int at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadInt: DeviceIoControl failed");
    }

    return value;
}

inline uint32_t ReadUInt32(uintptr_t address)
{
    uint32_t value = 0;

    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&value),
        sizeof(value)
    ))
    {
        std::cerr << "[-] Failed to read uint32_t at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadUInt32: DeviceIoControl failed");
    }

    return value;
}

inline bool ReadBuffer(uintptr_t address, void* buffer, size_t size)
{
    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(buffer),
        size
    ))
    {
        std::cerr << "[-] Failed to read buffer at 0x"
            << std::hex << address
            << " (" << std::dec << size << " bytes)" << std::endl;
        return false;
    }

    return true;
}

class text
{
public:
    char word[64];
};

inline text ReadTextStruct(uintptr_t address)
{
    text t{};
    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(&t),
        sizeof(t)))
    {
        std::cerr << "[-] Failed to read text struct at 0x"
            << std::hex << address << std::dec << std::endl;
        throw std::runtime_error("ReadTextStruct: DeviceIoControl failed");
    }
    return t;
}

inline std::string ReadFNameWord(uintptr_t fName)
{
    constexpr uintptr_t offset = 0x10;
    uintptr_t textAddr = fName + offset;

    text t = ReadTextStruct(textAddr);

    size_t len = strnlen(t.word, sizeof(t.word));
    return std::string(t.word, len);
}



inline DWORD GetProcessIdByName(const std::wstring& processName)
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

inline void LogError(std::string message) {
    std::cerr << "[-] " << message << std::endl;
}

inline void Log(std::string message) {
    std::cerr << "[*] " << message << std::endl;
}

inline void LogSucces(std::string message) {
    std::cerr << "[+] " << message << std::endl;
}

inline int GetID(uintptr_t actor)
{
    return *(int*)(actor + 0x18);
}

inline std::string GetNameFromId(int ID) {
    try {
        DWORD_PTR fNamePtr = ReadUIntPtr(GNames + int(ID / 0x4000) * 0x8);
        DWORD_PTR fName = ReadUIntPtr(fNamePtr + 0x8 * int(ID % 0x4000));
        try {
            std::string word = ReadFNameWord(fName);
            return word;
        }
        catch (const std::exception& e) {
            std::cerr << "Erreur lecture: " << e.what() << std::endl;
            return std::string("");
        }
    }
    catch (int e)
    {
        return std::string("");
    }
}