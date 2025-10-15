#include "cheat.h"
#include "SDK/sdk.h"
#include "features.h"

#include <dwmapi.h>
#include <d3d11.h>
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_dx11.h"
#include "ImGui/imgui_impl_win32.h"

uintptr_t Cheat::BaseAddress = 0;
uintptr_t Cheat::GWorldAddress = 0;
uintptr_t Cheat::GNamesAddress = 0;
uintptr_t Cheat::GObjectsAddress = 0;

void Cheat::InitCheat() {
    std::wstring targetName = L"SotGame.exe";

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

        uintptr_t cameraManager = ReadUIntPtr(playerController + APlayerController::PlayerCameraManager);
        if (!cameraManager) { LogError("cameraManager == 0\n"); return; }

        uintptr_t addr0 = BaseAddress + 0x08BD3CB8;
        uintptr_t ptr = ReadUIntPtr(addr0);
        uintptr_t ptr2 = ReadUIntPtr(ptr + 0x60);
        uintptr_t ptr3 = ReadUIntPtr(ptr2 + 0x8);
        uintptr_t ptr4 = ReadUIntPtr(ptr3 + 0x0);
        static float old_fov = ReadFloat(ptr4 + 0x10);

        //fov
        WriteFloat(ptr4 + 0x10, features::FOV ? features::fov_value : old_fov);
        //WriteFloat(cameraManager + APlayerCameraManager::DefaultFOV + 0x4, features::fov_value);

        //nosprint
        WriteFloat(acknowledgedPawn + AAthenaPlayerCharacter::CameraFOVWhenSprinting, features::noSprint ? 83.0f : 90.5f);



        uintptr_t wieldedItemComponent = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::WieldedItemComponent);
        if (!wieldedItemComponent) return;

        uintptr_t currentlyWieldedItem = ReadUIntPtr(wieldedItemComponent + UWieldedItemComponent::CurrentlyWieldedItem);
        if (!currentlyWieldedItem) return;

        uintptr_t weaponParams = ReadUIntPtr(currentlyWieldedItem + AProjectileWeapon::WeaponParameters);
        if (!weaponParams) return;

        float reloadDuration = ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::ReloadDuration);
        if (!reloadDuration) return;

        //when got weapon
        if (std::fabs(reloadDuration - 2.1f) < 0.05f ||
            std::fabs(reloadDuration - 2.3f) < 0.05f ||
            std::fabs(reloadDuration - 1.7f) < 0.05f)
        {
            //no zoom
            float aimFov = features::noZoom ? (std::fabs(reloadDuration - 2.3f) < 0.05f ? 58.0f : 78.0f) : (std::fabs(reloadDuration - 2.3f) < 0.05f ? 30.0f : 60.0f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::InAimFOV, aimFov);

            uintptr_t ProjectileCooldownService = ReadUIntPtr(gameState + AthenaGameState::ProjectileCooldownService);
            if (!ProjectileCooldownService) { LogError("ProjectileCooldownService == 0\n"); return; }

            uintptr_t ProjectileCooldownServiceSettings = ReadUIntPtr(ProjectileCooldownService + ProjectileCooldownService::ProjectileCooldownServiceSettings);
            if (!ProjectileCooldownServiceSettings) { LogError("ProjectileCooldownServiceSettings == 0\n"); return; }

            //QS
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::IntoAimingDuration, features::fastScope ? 0.0f : 0.2f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::RecoilDuration, features::fastReload ? 0.0f : 0.6f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::EquipDuration, features::QS ? 0.0f : 1.0f);
            WriteFloat(ProjectileCooldownServiceSettings + ProjectileCooldownServiceSettings::ProjectileCooldownTime, features::fastShoot ? 0.0001f : 1.0f);
            WriteFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::SecondsUntilZoomStarts, features::fastZoom ? 0.0f : 0.2f);
        }

        uintptr_t persistentLevel = ReadUIntPtr(GWorldAddress + UWorld::PersistentLevel);
        int32_t ActorCount = ReadInt(persistentLevel + ULevel::Actors + 0x8);
        uintptr_t ActorList = ReadUIntPtr(persistentLevel + ULevel::Actors);

        for (int i = 0; i < ActorCount; i++)
        {
            uintptr_t Actor = ReadUIntPtr(ActorList + (i * 0x8));
            if (!Actor) continue;

            uint64_t ActorId = ReadUInt64(Actor + 0x24);
            if (!ActorId) continue;

            std::string ActorName = GetNameFromId(ActorId, GNamesAddress);

            if (features::ESP)
            {
                /*if (ActorName.find("BP_PlayerPirate_C") != std::string::npos)
                {
                    uintptr_t healthComponent = ReadUIntPtr(Actor + AAthenaCharacter::HealthComponent);
                    float health = ReadFloat(healthComponent + UHealthComponent::CurrentHealthInfo);
                    float maxHealth = ReadFloat(healthComponent + UHealthComponent::MaxHealth);

                    uintptr_t playerState = ReadUIntPtr(Actor + APawn::PlayerState);
                    uintptr_t namePtr = ReadUIntPtr(playerState + APlayerState::PlayerName);
                    std::string playerName = ReadFString(namePtr);

                    uintptr_t rootComponent = ReadUIntPtr(Actor + AActor::RootComponent);
                    Vector3 worldPos = ReadVector3(rootComponent + USceneComponent::RelativeLocation);
                    if (worldPos.IsZero()) { LogError("worldPos == 0\n"); continue; }
                    Vector3 camRot = ReadVector3(cameraManager + APlayerCameraManager::CameraCache + FCameraCacheEntry::POV + FMinimalViewInfo::Rotation);
                    if (camRot.IsZero()) { LogError("camRot == 0\n"); continue;}
                    Vector3 camLoc = ReadVector3(cameraManager + APlayerCameraManager::CameraCache + FCameraCacheEntry::POV + FMinimalViewInfo::Location);
                    if (camLoc.IsZero()) { LogError("camLoc == 0\n"); continue;}

                    Vector3 empty;
                    float fov = ReadFloat(cameraManager + APlayerCameraManager::DefaultFOV + 0x4);

                    Vector2 Screen;
                    if (WorldToScreen(worldPos, &Screen, camRot, camLoc, fov))
                    {
                        Vector3 headPos = Vector3(worldPos.x, worldPos.y, worldPos.z + 100);

                        Vector2 ScreenTop;
                        if (WorldToScreen(headPos, &ScreenTop, camRot, camLoc, fov))
                        {
                            int hi = (Screen.y - ScreenTop.y) * 2;
                            int wi = hi * 0.65;

                            DrawBox(ScreenTop.x - wi / 2, ScreenTop.y, wi, hi, { 1.0f, 0.0f, 0.0f, 1.0f });
                        }
                    }
                }*/
            }

            if (ActorName.find("BP_PlayerPirate_C") != std::string::npos) //nom de la fog
            {
                if (!features::noFog) return;
                //del
            }
        }
    }
    catch (const std::exception& e) {
        LogError(std::string("Exception: ") + e.what());
    };
}