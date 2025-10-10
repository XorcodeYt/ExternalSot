#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <iostream>
#include <conio.h>
#include <cmath>

#include "utils.h"

int main()
{
    std::wstring targetName = L"SotGame.exe";

    comDriver::pid = static_cast<ULONG>(GetProcessIdByName(targetName));
	comDriver::InitDriver();

    std::cout << "PID: " << comDriver::pid << std::endl;
    if (comDriver::hDriver != INVALID_HANDLE_VALUE) {
        std::wcout << L"Driver handle OK" << std::endl;
    }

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
    std::cout << "GWorld       : " << "0x" << std::hex << uWorld << std::dec << std::endl;
    std::cout << "GNames       : " << "0x" << std::hex << gNames << std::dec << std::endl;
    std::cout << "GObjects     : " << "0x" << std::hex << gObjects << std::dec << std::endl;
	std::cout << std::endl;

	////////////////////////////// WAIT FOR GAME START //////////////////////////////
    std::cout << "Press a key when ur in a game nigga..." << std::endl;
    _getch();


	static float fov = 120.0f;

    while (true) {
        try {

            uintptr_t gameInstance = ReadUIntPtr(uWorld + UWorld::OwningGameInstance);
            if (!gameInstance) { std::cerr << "gameInstance == 0\n"; continue; }

            uintptr_t localPlayersArray = ReadUIntPtr(gameInstance + UGameInstance::LocalPlayers);
            if (!localPlayersArray) { std::cerr << "localPlayersArray == 0\n"; continue; }

            uintptr_t localPlayer = ReadUIntPtr(localPlayersArray);
            if (!localPlayer) { std::cerr << "localPlayer == 0\n"; continue; }

            uintptr_t playerController = ReadUIntPtr(localPlayer + UPlayer::PlayerController);
            if (!playerController) { std::cerr << "playerController == 0\n"; continue; }

            uintptr_t acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
            if (!acknowledgedPawn) { std::cerr << "acknowledgedPawn == 0\n"; continue; }

            uintptr_t wieldedItemComponent = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
            if (!wieldedItemComponent) { std::cerr << "wieldedItemComponent == 0\n"; continue; }

            uintptr_t currentlyWieldedItem = ReadUIntPtr(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
            if (!currentlyWieldedItem) { std::cerr << "currentlyWieldedItem == 0\n"; continue; }

            uintptr_t weaponParams = ReadUIntPtr(currentlyWieldedItem + AProjectileWeapon::WeaponParameters);
            float reloadDuration = static_cast<float>(ReadUIntPtr(weaponParams + WeaponParameters::ReloadDuration));

            std::cout << "ReloadDuration: " << reloadDuration << std::endl;
        }
        catch (const std::exception& e) {
            std::cerr << "Exception: " << e.what() << std::endl;
        };
        Sleep(100);
	}

    return 0;
}