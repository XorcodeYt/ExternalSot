#pragma once
#include <Windows.h>

static const uintptr_t GWorld   = 0x8BF8DD0;
static const uintptr_t GNames   = 0x8B1CF88;
static const uintptr_t GObjects = 0x8B21148 - 0x8;

struct UWorld
{
    static const uintptr_t OwningGameInstance = 0x250;
	static const uintptr_t PersistentLevel = 0x60;
	static const uintptr_t GameState = 0x40;
};

struct Level
{
    static const uintptr_t ActorCluster = 0xc8;
    static const uintptr_t AActors = 0x00A0;
};

struct LevelActorContainer
{
	static const uintptr_t Actors = 0x28;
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
    static const uintptr_t AcknowledgedPawn = 0x410;
	static const uintptr_t PlayerCameraManager = 0x430;
};

struct APlayerCameraManager
{
    static const uintptr_t CameraCache = 0x410;
};

struct FCameraCacheEntry
{
    static const uintptr_t POV = 0x10;
};

struct FMinimalViewInfo
{
    static const uintptr_t FOV = 0x28;
};

struct AProjectileWeapon
{
    static const uintptr_t WeaponParameters = 0x848;
};

struct WeaponParameters
{
    static const uintptr_t InAimFOV = 0x198;
    static const uintptr_t EquipDuration = 0x0C;
    static const uintptr_t IntoAimingDuration = 0x10;
    static const uintptr_t RecoilDuration = 0x14;
    static const uintptr_t ReloadDuration = 0x18;
    static const uintptr_t InaccuracySeed = 0x54;
    static const uintptr_t ProjectileDistributionMaxAngle = 0x58;
    static const uintptr_t SecondsUntilZoomStarts = 0x178;
    static const uintptr_t AmmoParams = 0x80;
    static const uintptr_t HipFireProjectileShotParams = 0x1c;
    static const uintptr_t AimDownSightsProjectileShotParams = 0x38;
};

struct AAthenaPlayerCharacter
{
    static const uintptr_t FirstPersonCamera = 0xdd0;
    static const uintptr_t CameraFOVWhenSprinting = 0xF50;
};

struct AAthenaCharacter
{
    static const uintptr_t WieldedItemComponent = 0x870;
};

struct UWieldedItemComponent
{
    static const uintptr_t CurrentlyWieldedItem = 0x2E0;
};

struct CameraComponent
{
	static const uintptr_t FieldOfView = 0x2d0;
};

struct ProjectileCooldownServiceSettings
{
	static const uintptr_t ProjectileCooldownTime = 0x38;
};

struct ProjectileCooldownService
{
    static const uintptr_t ProjectileCooldownServiceSettings = 0x3c8;
};

struct AthenaGameState
{
    static const uintptr_t ProjectileCooldownService = 0x808;
};