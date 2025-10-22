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

        uintptr_t localPlayersArray = ReadUIntPtr(gameInstance + UGameInstance::LocalPlayers);
        if (!localPlayersArray) { LogError("localPlayersArray == 0\n"); return; }

        uintptr_t localPlayer = ReadUIntPtr(localPlayersArray);
        if (!localPlayer) { LogError("localPlayer == 0\n"); return; }

        uintptr_t playerController = ReadUIntPtr(localPlayer + UPlayer::PlayerController);
        if (!playerController) { LogError("playerController == 0\n"); return; }

        uintptr_t cameraManager = ReadUIntPtr(playerController + APlayerController::PlayerCameraManager);
        if (!cameraManager) { LogError("cameraManager == 0\n"); return; }
    }
    catch (const std::exception& e) {
        LogError(std::string("Exception: ") + e.what());
    };
}