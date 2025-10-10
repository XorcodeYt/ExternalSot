#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <iostream>
#include <conio.h>
#include <cmath>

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
    std::wstring targetName = L"SotGame.exe";

    comDriver::pid = static_cast<ULONG>(GetProcessIdByName(targetName));
	comDriver::InitDriver();

    std::cout << "PID: " << comDriver::pid << std::endl;
    std::cout << "Handle: 0x" << std::hex << reinterpret_cast<uintptr_t>(comDriver::hDriver) << std::dec << std::endl;

    uintptr_t base     = comDriver::GetModuleBase(targetName);
    if (base == 0) {
        std::cerr << "base == 0\n";
        return 1;
	}

    uintptr_t uWorld   = ReadUIntPtr(base + GWorld);
    if (uWorld == 0) {
        std::cerr << "uWorld == 0\n";
        return 1;
	}

    uintptr_t gNames   = ReadUIntPtr(base + GNames);
    if (gNames == 0) {
        std::cerr << "gNames == 0\n";
        return 1;
    }

    uintptr_t gObjects = ReadUIntPtr(base + GObjects);
    if (gObjects == 0) {
        std::cerr << "gObjects == 0\n";
        return 1;
    }

    std::cout << std::endl;
	std::cout << "Base Address : " << "0x" << std::hex << base << std::dec << std::endl;
	std::cout << "GWorld       : " << "0x" << std::hex << base + GWorld << std::dec << std::endl;
	std::cout << "GNames       : " << "0x" << std::hex << base + GNames << std::dec << std::endl;
	std::cout << "GObjects     : " << "0x" << std::hex << base + GObjects << std::dec << std::endl;
    std::cout << "----------------------------------" << std::endl;
    std::cout << "GWorld       : " << "0x" << std::hex << uWorld << std::dec << std::endl;
    std::cout << "GNames       : " << "0x" << std::hex << gNames << std::dec << std::endl;
    std::cout << "GObjects     : " << "0x" << std::hex << gObjects << std::dec << std::endl;
	std::cout << std::endl;

	////////////////////////////// WAIT FOR GAME START //////////////////////////////
    std::cout << "Press a key when ur in a game nigga..." << std::endl;
    _getch();


	float fov = 120.0f;

    while (true) {
        try {

            uintptr_t gameInstance = ReadUIntPtr(uWorld + UWorld::OwningGameInstance);
            if (gameInstance == 0) {
                std::cerr << "gameInstance == 0\n";
                continue;
            }

            uintptr_t localPlayersArray = ReadUIntPtr(gameInstance + UGameInstance::LocalPlayers);
            if (localPlayersArray == 0) {
                std::cerr << "localPlayersArray == 0\n";
                continue;
            }

            uintptr_t localPlayer = ReadUIntPtr(localPlayersArray);
            if (localPlayer == 0) {
                std::cerr << "localPlayer == 0\n";
                continue;
            }

            uintptr_t playerController = ReadUIntPtr(localPlayer + UPlayer::PlayerController);
            if (playerController == 0) {
                std::cerr << "playerController == 0\n";
                continue;
            }

            uintptr_t acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
            if (acknowledgedPawn == 0) {
                std::cerr << "acknowledgedPawn == 0\n";
                continue;
            }

            uintptr_t wieldedItemComponent = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
            if (wieldedItemComponent == 0) {
                std::cerr << "wieldedItemComponent == 0\n";
                continue;
            }

            uintptr_t currentlyWieldedItem = ReadUIntPtr(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
            if (currentlyWieldedItem == 0) {
                std::cerr << "currentlyWieldedItem == 0\n";
                continue;
            }

            float reloadDuration = static_cast<float>(ReadUIntPtr(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::ReloadDuration));
            if (reloadDuration == 0) {
                std::cerr << "reloadDuration == 0\n";
                continue;
            }


            // FOV
            WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, fov);
            WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::FirstPersonCamera + CameraComponent::FieldOfView, fov);

            if (std::abs(reloadDuration - 2.1f) < 0.05f ||
                std::abs(reloadDuration - 2.3f) < 0.05f ||
                std::abs(reloadDuration - 1.7f) < 0.05f)
            {
                WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, fov);

                // QS
                WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::IntoAimingDuration, 0.f);
                WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::RecoilDuration, 0.f);
                WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::EquipDuration, 0.f);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Exception: " << e.what() << std::endl;
        };
        Sleep(100);
	}

    return 0;
}