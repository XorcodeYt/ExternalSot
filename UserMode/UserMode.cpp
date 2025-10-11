#include <windows.h>
#include <tlhelp32.h>
#include <string>
#include <iostream>
#include <conio.h>
#include <cmath>
#include <sstream>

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

    std::ostringstream oss;

    oss << "GWorld       : 0x" << std::hex << uWorld;
    LogSucces(oss.str());
    oss.str("");
    oss.clear();

    oss << "GNames       : 0x" << std::hex << gNames;
    LogSucces(oss.str());
    oss.str("");
    oss.clear();

    oss << "GObjects     : 0x" << std::hex << gObjects;
    LogSucces(oss.str());
    oss.str("");
    oss.clear();

    while (true) {
        try {
            uintptr_t gameInstance = ReadUIntPtr(uWorld + UWorld::OwningGameInstance);
            if (!gameInstance) { LogError("gameInstance == 0\n"); continue; }

            uintptr_t localPlayersArray = ReadUIntPtr(gameInstance + UGameInstance::LocalPlayers);
            if (!localPlayersArray) { LogError("localPlayersArray == 0\n"); continue; }

            uintptr_t localPlayer = ReadUIntPtr(localPlayersArray);
            if (!localPlayer) { LogError("localPlayer == 0\n"); continue; }

            uintptr_t playerController = ReadUIntPtr(localPlayer + UPlayer::PlayerController);
            if (!playerController) { LogError("playerController == 0\n"); continue; }

            uintptr_t acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
            if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); continue; }

            uintptr_t wieldedItemComponent = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
            if (!wieldedItemComponent) { LogError("wieldedItemComponent == 0\n"); continue; }

            //WEAPON
            uintptr_t currentlyWieldedItem = ReadUIntPtr(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
            if (!currentlyWieldedItem) { LogError("currentlyWieldedItem == 0\n"); continue; }

            uintptr_t weaponParams = ReadUIntPtr(currentlyWieldedItem + AProjectileWeapon::WeaponParameters);
			if (!weaponParams) { LogError("weaponParams == 0\n"); continue; }

            float reloadDuration = ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::ReloadDuration);
			if (reloadDuration == 0.0f) { LogError("reloadDuration == 0\n"); continue; }

			//CAMERA / FOV
            uintptr_t playerCameraManager = ReadUIntPtr(playerController + APlayerController::PlayerCameraManager);
			uintptr_t cameraCache = playerCameraManager + APlayerCameraManager::CameraCache;

            float playerFov = ReadFloat(cameraCache + FCameraCacheEntry::POV + FMinimalViewInfo::FOV);
            if (playerFov == 0.0f) { LogError("reloadDuration == 0\n"); continue; }

            float fov = 120.0f / playerFov * 78;

			// WITH WEAPON EQUIPPED
            if (std::fabs(reloadDuration - 2.1f) < 0.05f ||
                std::fabs(reloadDuration - 2.3f) < 0.05f ||
                std::fabs(reloadDuration - 1.7f) < 0.05f)
            {
                //QS VALUES A CHANGER
				WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::IntoAimingDuration, 0.0f);
                WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::EquipDuration, 0.0f);
                WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::RecoilDuration, 0.0f);
                if (std::fabs(reloadDuration - 2.3f) < 0.05f)
                    WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::SecondsUntilZoomStarts, 0.0f);

                //FOV
				WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, fov);
                WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, fov); 
            }
        }
        catch (const std::exception& e) {
            LogError(std::string("Exception: ") + e.what());
        };
        Sleep(100);
	}

    return 0;
}