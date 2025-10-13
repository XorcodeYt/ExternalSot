#include "cheat.h"
#include "SDK/sdk.h"
#include "features.h"

uintptr_t Cheat::BaseAddress = 0;
uintptr_t Cheat::GWorldAddress = 0;
uintptr_t Cheat::GNamesAddress = 0;
uintptr_t Cheat::GObjectsAddress = 0;

void Cheat::InitCheat() {
    std::wstring targetName = L"SotGame.exe";

    comDriver::pid = static_cast<ULONG>(GetProcessIdByName(targetName));
    comDriver::InitDriver();

    std::cout << "PID: " << comDriver::pid << std::endl;
    if (comDriver::hDriver != INVALID_HANDLE_VALUE) {
        std::wcout << L"Driver handle OK" << std::endl;
    }

    BaseAddress = comDriver::GetModuleBase(targetName);
    if (BaseAddress == 0) {
        std::cerr << "base == 0\n";
        return;
    }

    GWorldAddress = ReadUIntPtr(BaseAddress + GWorld);
    if (GWorldAddress == 0) {
        std::cerr << "uWorld == 0\n";
        return;
    }

    GNamesAddress = ReadUIntPtr(BaseAddress + GNames);
    if (GNamesAddress == 0) {
        std::cerr << "gNames == 0\n";
        return;
    }

    GObjectsAddress = ReadUIntPtr(BaseAddress + GObjects);
    if (GObjectsAddress == 0) {
        std::cerr << "gObjects == 0\n";
        return;
    }

    std::cout << "BaseAddress  : 0x" << std::hex << BaseAddress << std::endl;
    std::cout << "GWorld       : 0x" << std::hex << GWorldAddress << std::endl;
    std::cout << "GNames       : 0x" << std::hex << GNamesAddress << std::endl;
    std::cout << "GObjects     : 0x" << std::hex << GObjectsAddress << std::endl;
}

void Cheat::RefreshCheat() {
    try {

        uintptr_t gameInstance = ReadUIntPtr(GWorldAddress + UWorld::OwningGameInstance);
        if (!gameInstance) { LogError("gameInstance == 0\n"); return; }

        uintptr_t gameState = ReadUIntPtr(GWorldAddress + UWorld::GameState);
        if (!gameState) { LogError("gameState == 0\n"); return; }

        uintptr_t localPlayersArray = ReadUIntPtr(gameInstance + UGameInstance::LocalPlayers);
        if (!localPlayersArray) { LogError("localPlayersArray == 0\n"); return; }

        uintptr_t localPlayer = ReadUIntPtr(localPlayersArray);
        if (!localPlayer) { LogError("localPlayer == 0\n"); return; }

        uintptr_t playerController = ReadUIntPtr(localPlayer + UPlayer::PlayerController);
        if (!playerController) { LogError("playerController == 0\n"); return; }

        uintptr_t acknowledgedPawn = ReadUIntPtr(playerController + APlayerController::AcknowledgedPawn);
        if (!acknowledgedPawn) { LogError("acknowledgedPawn == 0\n"); return; }

        uintptr_t addr0 = BaseAddress + 0x08BD3CB8;
        uintptr_t ptr = ReadUIntPtr(addr0);
        uintptr_t ptr2 = ReadUIntPtr(ptr + 0x60);
        uintptr_t ptr3 = ReadUIntPtr(ptr2 + 0x8);
        uintptr_t ptr4 = ReadUIntPtr(ptr3 + 0x0);
        static float old_fov = ReadFloat(ptr4 + 0x10);

        if (features::FOV)
        {
            WriteFloat(ptr4 + 0x10, features::fov_value);
        }
        else
        {
            WriteFloat(ptr4 + 0x10, old_fov);
        }

        if (features::noSprint)
        {
            WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, 83.0f);
        }
        else
        {
            WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, 90.5f);
        }

        uintptr_t wieldedItemComponent = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
        if (!wieldedItemComponent) return;

        uintptr_t currentlyWieldedItem = ReadUIntPtr(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
        if (!currentlyWieldedItem) return;

        uintptr_t weaponParams = ReadUIntPtr(currentlyWieldedItem + AProjectileWeapon::WeaponParameters);
        if (!weaponParams) return;

        float reloadDuration = ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::ReloadDuration);
        if (!reloadDuration) return;

        if (std::fabs(reloadDuration - 2.1f) < 0.05f ||
            std::fabs(reloadDuration - 2.3f) < 0.05f ||
            std::fabs(reloadDuration - 1.7f) < 0.05f)
        {
            if (features::noZoom)
            {
                if (std::fabs(reloadDuration - 2.3f) < 0.05f)
                {
                    WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, 58.0f);
                }
                else
                {
                    WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, 78.0f);
                }
            }
            else
            {
                if (std::fabs(reloadDuration - 2.3f) < 0.05f)
                {
                    WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, 30.0f);
                }
                else
                {
                    WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, 60.0f);
                }
            }

            uintptr_t ProjectileCooldownService = ReadUIntPtr(gameState + AthenaGameState::ProjectileCooldownService);
            if (!ProjectileCooldownService) { LogError("ProjectileCooldownService == 0\n"); return; }

            uintptr_t ProjectileCooldownServiceSettings = ReadUIntPtr(ProjectileCooldownService + ProjectileCooldownService::ProjectileCooldownServiceSettings);
            if (!ProjectileCooldownServiceSettings) { LogError("ProjectileCooldownServiceSettings == 0\n"); return; }

        
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::IntoAimingDuration, features::fastScope ? 0.0f : 0.2f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::RecoilDuration, features::fastReload ? 0.0f : 0.6f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::EquipDuration, features::QS ? 0.0f : 1.0f);
            WriteFloat(ProjectileCooldownServiceSettings + ProjectileCooldownServiceSettings::ProjectileCooldownTime, features::fastShoot ? 0.0001f : 1.0f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::SecondsUntilZoomStarts, features::fastZoom ? 0.0f : 0.2f);
        }
    }
    catch (const std::exception& e) {
        LogError(std::string("Exception: ") + e.what());
    };
}
