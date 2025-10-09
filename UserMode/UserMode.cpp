#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <iostream>
#include <conio.h>

#include "utils.h"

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

    uintptr_t base     = static_cast<uintptr_t>(comDriver::GetModuleBase(targetName));
    if (base == 0) {
        std::cerr << "base == 0\n";
        return 1;
	}

	uintptr_t uWorld   = static_cast<uintptr_t>(ReadULong(base + GWorld));
    if (uWorld == 0) {
        std::cerr << "uWorld == 0\n";
        return 1;
	}

	uintptr_t gNames   = static_cast<uintptr_t>(ReadULong(base + GNames));
    if (gNames == 0) {
        std::cerr << "gNames == 0\n";
        return 1;
    }

	uintptr_t gObjects = static_cast<uintptr_t>(ReadULong(base + GObjects));
    if (gObjects == 0) {
        std::cerr << "gObjects == 0\n";
        return 1;
    }

	std::cout << "Base Address : " << "0x" << std::hex << base << std::dec << std::endl;
	std::cout << "GWorld       : " << "0x" << std::hex << uWorld << std::dec << std::endl;
	std::cout << "GNames       : " << "0x" << std::hex << gNames << std::dec << std::endl;
	std::cout << "GObjects     : " << "0x" << std::hex << gObjects << std::dec << std::endl;


	////////////////////////////// WAIT FOR GAME START //////////////////////////////
    std::cout << "Press a key when ur in a game nigga..." << std::endl;
    _getch();


    uint64_t gameInstance = ReadULong(uWorld + UWorld::OwningGameInstance);
    if (gameInstance == 0) {
        std::cerr << "gameInstance == 0\n";
        return 1;
    }

    uint64_t localPlayersArray = ReadULong(gameInstance + UGameInstance::LocalPlayers);
    if (localPlayersArray == 0) {
        std::cerr << "localPlayersArray == 0\n";
        return 1;
    }

    uint64_t localPlayer = ReadULong(localPlayersArray);
    if (localPlayer == 0) {
        std::cerr << "localPlayer == 0\n";
        return 1;
    }

    uint64_t playerController = ReadULong(localPlayer + UPlayer::PlayerController);
    if (playerController == 0) {
        std::cerr << "playerController == 0\n";
        return 1;
    }

    uint64_t acknowledgedPawn = ReadULong(playerController + APlayerController::AcknowledgedPawn);
    if (acknowledgedPawn == 0) {
        std::cerr << "acknowledgedPawn == 0\n";
        return 1;
    }

    uint64_t wieldedItemComponent = ReadULong(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
    if (wieldedItemComponent == 0) {
        std::cerr << "wieldedItemComponent == 0\n";
        return 1;
    }

    uint64_t currentlyWieldedItem = ReadULong(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
    if (currentlyWieldedItem == 0) {
        std::cerr << "currentlyWieldedItem == 0\n";
        return 1;
    }

	float fov = 120.0f;

    while (true) {
        try {

			WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, fov);
            WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::FirstPersonCamera + CameraComponent::FieldOfView, fov);
			WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, fov);
        }
        catch (const std::exception& e) {
            std::cerr << "Exception: " << e.what() << std::endl;
        };
        Sleep(100);
	}

    return 0;
}