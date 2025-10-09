#pragma once
#include <Windows.h>

// BASE
static const ULONGLONG GWorld   = 0x8BF8DD0;
static const ULONGLONG GNames   = 0x8B1CF88;
static const ULONGLONG GObjects = 0x8B21148 - 0x8;

struct UWorld
{
    static const ULONGLONG OwningGameInstance = 0x250;
};

struct UGameInstance
{
    static const ULONGLONG LocalPlayers = 0x38;
};

struct UPlayer
{
    static const ULONGLONG PlayerController = 0x30;
};

struct APlayerController
{
    static const ULONGLONG AcknowledgedPawn = 0x410;
};

// FOV
struct AProjectileWeapon
{
    static const ULONGLONG WeaponParameters = 0x848;
};

struct WeaponParameters
{
    static const ULONGLONG InAimFOV = 0x198;
    static const ULONGLONG EquipDuration = 0x0C;
    static const ULONGLONG IntoAimingDuration = 0x10;
    static const ULONGLONG RecoilDuration = 0x14;
    static const ULONGLONG ReloadDuration = 0x18;
    static const ULONGLONG InaccuracySeed = 0x54;
    static const ULONGLONG ProjectileDistributionMaxAngle = 0x58;
    static const ULONGLONG SecondsUntilZoomStarts = 0x178;
    static const ULONGLONG AmmoParams = 0x80;
    static const ULONGLONG HipFireProjectileShotParams = 0x1c;
    static const ULONGLONG AimDownSightsProjectileShotParams = 0x38;
};

struct AAthenaPlayerCharacter
{
    static const ULONGLONG FirstPersonCamera = 0xdd0;
    static const ULONGLONG CameraFOVWhenSprinting = 0xF50;
};

struct AAthenaCharacter
{
    static const ULONGLONG WieldedItemComponent = 0x870;
};

struct UWieldedItemComponent
{
    static const ULONGLONG CurrentlyWieldedItem = 0x2E0;
};

struct CameraComponent
{
	static const ULONGLONG FieldOfView = 0x2d0;
};