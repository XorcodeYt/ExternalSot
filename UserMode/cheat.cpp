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
        //WriteFloat(ptr4 + 0x10, features::FOV ? features::fov_value : old_fov);
        //A test
        WriteFloat(cameraManager + APlayerCameraManager::DefaultFOV + 0x4, features::fov_value);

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

        //pas sur que ca marche
        if (features::fastBlackscreen)
        {
            uintptr_t ActionStateCreatorDefinition = ReadUIntPtr(acknowledgedPawn + AAthenaCharacter::ActionStateCreatorDefinition);
            if (!ActionStateCreatorDefinition) return;
            uintptr_t DeadParams = ReadUIntPtr(ActionStateCreatorDefinition + HumanoidActionStateCreatorDefinition::DeadParams);
            if (!DeadParams) return;
            uintptr_t LeaveGhostShipParams = ReadUIntPtr(ActionStateCreatorDefinition + HumanoidActionStateCreatorDefinition::LeaveGhostShipParams);
            if (!LeaveGhostShipParams) return;

            WriteFloat(LeaveGhostShipParams + LeaveGhostShipActionStateParams::FadeDelay, 0.0f);
            WriteFloat(LeaveGhostShipParams + LeaveGhostShipActionStateParams::FadeDuration, 0.0f);
            WriteFloat(LeaveGhostShipParams + LeaveGhostShipActionStateParams::FadeEventTimeout, 0.0f);
            WriteFloat(LeaveGhostShipParams + LeaveGhostShipActionStateParams::FadeServerTimeout, 0.0f);

            WriteFloat(DeadParams + DeadActionStateParams::FadeDelay, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::FadeDuration, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::DeathCameraDelay, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::DeathCameraBlackFadeDelay, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::DeathCameraBlackFadeDuration, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::DeathCameraDelayBeforeEvaporate, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::FadeEventTimeout, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::FadeServerTimeout, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::DeathCameraBlackFadeEventTimeout, 0.0f);
            WriteFloat(DeadParams + DeadActionStateParams::DeathCameraBlackFadeServerTimeout, 0.0f);
        }

        //check ca sur les throables
        if (features::fastThroables)
        {
            std::cout << "EquipDuration : " << ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::EquipDuration) << "\n";
            std::cout << "IntoAimingDuration : " << ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::IntoAimingDuration) << "\n";
            std::cout << "RecoilDuration : " << ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::RecoilDuration) << "\n";
            std::cout << "ReloadDuration : " << ReadFloat(currentlyWieldedItem + AProjectileWeapon::WeaponParameters + WeaponParameters::ReloadDuration) << "\n";
        }   

        if (features::ESP)
        {
            uintptr_t persistentLevel = ReadUIntPtr(GWorldAddress + UWorld::PersistentLevel);
            int32_t ActorCount = ReadInt(persistentLevel + ULevel::Actors + 0x8);
            uintptr_t ActorList = ReadUIntPtr(persistentLevel + ULevel::Actors);
            std::cout << "Actors count: " << ActorCount << " \n";

            for (int i = 0; i < 10; i++) // juste les 10 premiers pour debug
            {
                uintptr_t Actor = ReadUIntPtr(ActorList + (i * 0x8));
                if (!Actor) continue;

                uint32_t idx = ReadUInt32(Actor + 0x18); // MERDE ca retourne le mm ID pour des acteurs differents alors que c le bon offset
                uint32_t num = ReadUInt32(Actor + 0x1C); 

                std::cout << "Actor[" << i << "] index=" << idx
                    << " num=" << num
                    << " addr=0x" << std::hex << Actor << std::dec << "\n";
            }
        }
    }
    catch (const std::exception& e) {
        LogError(std::string("Exception: ") + e.what());
    };
}