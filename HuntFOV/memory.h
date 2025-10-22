#pragma once
#define WIN32_LEAN_AND_MEAN

#include <Windows.h>
#include <TlHelp32.h>
#include <winternl.h>
#include <ntstatus.h>

#include <cstdint>
#include <string_view>
#include <vector>
#include <cstring>

#pragma comment(lib, "ntdll.lib")

extern "C" NTSTATUS NTAPI ZwProtectVirtualMemory(
    HANDLE ProcessHandle,
    PVOID* BaseAddress,
    PSIZE_T RegionSize,
    ULONG NewProtect,
    PULONG OldProtect
);

class Memory
{
private:
    std::uintptr_t processId = 0;
    HANDLE processHandle = nullptr;

public:
    Memory(const std::string_view processName) noexcept
    {
        ::PROCESSENTRY32 entry = { };
        entry.dwSize = sizeof(::PROCESSENTRY32);

        const auto snapShot = ::CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

        while (::Process32Next(snapShot, &entry))
        {
            if (!processName.compare(entry.szExeFile))
            {
                processId = entry.th32ProcessID;
                processHandle = ::OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
                break;
            }
        }

        if (snapShot)
            ::CloseHandle(snapShot);
    }

    ~Memory()
    {
        if (processHandle)
            CloseHandle(processHandle);
    }

    const std::uintptr_t GetModuleAddress(const std::string_view moduleName) const noexcept
    {
        ::MODULEENTRY32 entry = { };
        entry.dwSize = sizeof(::MODULEENTRY32);

        const auto snapShot = ::CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, processId);

        std::uintptr_t result = 0;

        while (::Module32Next(snapShot, &entry))
        {
            if (!moduleName.compare(entry.szModule))
            {
                result = reinterpret_cast<std::uintptr_t>(entry.modBaseAddr);
                break;
            }
        }

        if (snapShot)
            ::CloseHandle(snapShot);

        return result;
    }

    // Read process memory
    template <typename T>
    T Read(const std::uintptr_t& address) const noexcept
    {
        T value{};
        ::ReadProcessMemory(processHandle, reinterpret_cast<const void*>(address), &value, sizeof(T), nullptr);
        return value;
    }

    // Write process memory using ZwProtectVirtualMemory
    template <typename T>
    void Write(const std::uintptr_t& address, const T& value) const noexcept
    {
        ::WriteProcessMemory(processHandle, reinterpret_cast<void*>(address), &value, sizeof(T), nullptr);
    }

    // Write a series of NOPs
    void WriteNops(std::uintptr_t address, std::size_t count) const noexcept
    {
        std::vector<uint8_t> nops(count, 0x90);
        SIZE_T size = count;
        PVOID baseAddress = reinterpret_cast<PVOID>(address);
        ULONG oldProtect = 0;

        if (NT_SUCCESS(ZwProtectVirtualMemory(processHandle, &baseAddress, &size, PAGE_EXECUTE_READWRITE, &oldProtect)))
        {
            ::WriteProcessMemory(processHandle, reinterpret_cast<void*>(address), nops.data(), size, nullptr);
            ZwProtectVirtualMemory(processHandle, &baseAddress, &size, oldProtect, &oldProtect);
        }
    }
};