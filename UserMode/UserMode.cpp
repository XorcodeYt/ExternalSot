#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <iostream>
#include "driver_com.h"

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

int main()
{
    std::wstring targetName = L"SoTGame.exe";

    comDriver::pid = static_cast<ULONG>(GetProcessIdByName(targetName));
	comDriver::InitDriver();

    std::cout << "PID: " << comDriver::pid << std::endl;
    std::cout << "Handle: 0x" << std::hex << reinterpret_cast<uintptr_t>(comDriver::hDriver) << std::dec << std::endl;

    uintptr_t base = static_cast<uintptr_t>(comDriver::GetModuleBase(targetName));

	std::cout << "Base Address : " << "0x" << std::hex << base << std::dec << std::endl;

    return 0;
}
