#pragma once
#include <Windows.h>

static const uintptr_t GWorld = 0x8BF8DD0;
static const uintptr_t GNames = 0x8B1CF88;
static const uintptr_t GObjects = 0x8B21148 - 0x8;

struct UWorld
{
    static const uintptr_t OwningGameInstance = 0x250;
};

struct UGameInstance
{
    static const uintptr_t LocalPlayers = 0x38;
};

struct UPlayer
{
    static const uintptr_t PlayerController = 0x30;
};

struct APlayerController
{
    static const uintptr_t PlayerCameraManager = 0x430;
};

struct APlayerCameraManager
{
    static const uintptr_t CameraCache = 0x410;
    static const uintptr_t DefaultFOV = 0x3b8;
};

struct FCameraCacheEntry
{
    static const uintptr_t POV = 0x10;
};

struct FMinimalViewInfo
{
    static const uintptr_t Location = 0x0;
    static const uintptr_t Rotation = 0xC;
    static const uintptr_t FOV = 0x28;
};