#include <Windows.h>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include "driver_com.h"

#define PI 3.141592653589793238462643f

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

inline bool WriteNops(uintptr_t address, size_t count)
{
    if (count == 0)
        return false;

    std::vector<unsigned char> nopBytes(count, 0x90);

    ULONG oldProtect = 0;
    if (!comDriver::ProtectMemory(address, count, PAGE_EXECUTE_READWRITE, oldProtect)) {
        std::cerr << "ProtectMemory a échoué\n";
        return false;
    }

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(nopBytes.data()),
        address,
        count
    );

    ULONG tmp;
    comDriver::ProtectMemory(address, count, oldProtect, tmp);

    return result;
}

inline bool ReadBytes(uintptr_t address, size_t size, std::vector<unsigned char>& outBuffer)
{
    outBuffer.resize(size);
    if (!comDriver::ReadMemory(
        address,
        reinterpret_cast<uintptr_t>(outBuffer.data()),
        size
    )) {
        std::cerr << "[-] Failed to read bytes at 0x"
            << std::hex << address << std::dec << std::endl;
        return false;
    }
    return true;
}

inline bool WriteBytes(uintptr_t address, const std::vector<unsigned char>& buffer)
{
    ULONG oldProtect = 0;
    if (!comDriver::ProtectMemory(address, buffer.size(), PAGE_EXECUTE_READWRITE, oldProtect)) {
        std::cerr << "ProtectMemory failed\n";
        return false;
    }

    bool result = comDriver::WriteMemory(
        reinterpret_cast<uintptr_t>(buffer.data()),
        address,
        buffer.size()
    );

    ULONG tmp;
    comDriver::ProtectMemory(address, buffer.size(), oldProtect, tmp);

    return result;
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

int main()
{
    std::wstring targetName = L"HuntGame.exe";
    std::wstring DLLtargetName = L"GameHunt.dll";

    comDriver::pid = static_cast<ULONG>(GetProcessIdByName(targetName));
    if (comDriver::pid == 0) {
        MessageBoxA(nullptr, "Make sure the game is running", "Error", MB_ICONERROR);
        std::exit(EXIT_FAILURE);
    }

    comDriver::InitDriver();
    if (comDriver::hDriver == INVALID_HANDLE_VALUE) {
        MessageBoxA(nullptr, "Make sure the driver is mapped", "Error", MB_ICONERROR);
        std::exit(EXIT_FAILURE);
    }

    uintptr_t DllBase = comDriver::GetModuleBase(DLLtargetName);

    //nop
    uintptr_t fovNopAddr1 = DllBase + 0x258DF6; //0x258DF6
    uintptr_t fovNopAddr2 = DllBase + 0x259EC5; //0x259EC5
    uintptr_t fovNopAddr3 = DllBase + 0x259AFC; //0x259AFC
    
    //Fov addr
    uintptr_t fovAddr1 = ReadUIntPtr(DllBase + 0x2E66F58);
    uintptr_t fovAddr2 = ReadUIntPtr(fovAddr1 + 0x10);
    uintptr_t fovAddr3 = ReadUIntPtr(fovAddr2 + 0x0);
    uintptr_t fov = fovAddr3 + 0x19C;

    uintptr_t noRecoilAddr1 = ReadUIntPtr(DllBase + 0x03BC9958);
    uintptr_t noRecoilAddr2 = ReadUIntPtr(noRecoilAddr1 + 0xD10);
    uintptr_t noRecoilAddr3 = ReadUIntPtr(noRecoilAddr2 + 0x88);
    uintptr_t noRecoilAddr4 = ReadUIntPtr(noRecoilAddr3 + 0x0);
    uintptr_t noRecoilAddr5 = ReadUIntPtr(noRecoilAddr4 + 0x8);
    uintptr_t noRecoilAddr6 = ReadUIntPtr(noRecoilAddr5 + 0x60);
    uintptr_t camRot = noRecoilAddr6 + 0x290;

    //nops
    WriteNops(fovNopAddr1, 3);
    WriteNops(fovNopAddr2, 5);
    WriteNops(fovNopAddr3, 8);

    std::cout << std::endl;
    std::cout << "FOV addr : " << std::hex << fov << std::endl;
    std::cout << std::endl;


    std::atomic<float> fov_value(110 * (PI / 360));
    bool running = true;
    bool bnoRecoil = false;
    float noRecoilValue = 0.f;

    std::thread writer([&]() {
        while (running) {
            WriteFloat(fov, fov_value.load());
            
            if (bnoRecoil) {
                WriteFloat(camRot, noRecoilValue);
			}

            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });

    while (true) {
        std::cout << "Entrez la valeur de FOV (ou 'q' pour quitter ou 'r' pour noRecoil) : ";
        std::string input;
        std::cin >> input;

        if (input == "q" || input == "Q") {
            running = false;
            break;
        }

        if (input == "r" || input == "R") {
			noRecoilValue = ReadFloat(camRot);
            bnoRecoil = !bnoRecoil;
        }

		std::cout << "input = " << (bnoRecoil ? "ON" : "OFF") << std::endl;

        try {
            float newFov = std::stof(input);
            fov_value.store(newFov * (PI / 360));
            std::cout << "Nouvelle valeur FOV = " << newFov << std::endl;
        }
        catch (...) {
            std::cout << "Entrée invalide. Essayez encore." << std::endl;
        }
    }

    writer.join();
    return 0;
}