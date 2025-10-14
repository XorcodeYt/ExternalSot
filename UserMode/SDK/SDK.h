#pragma once
#include <Windows.h>

static const uintptr_t GWorld = 0x8BF8DD0;
static const uintptr_t GNames = 0x8B1CF88;
static const uintptr_t GObjects = 0x8B21148 - 0x8;

struct UWorld
{
    static const uintptr_t PersistentLevel = 0x60;
    static const uintptr_t OwningGameInstance = 0x250;
    static const uintptr_t GameState = 0x40;
};

struct ULevel
{
    static const uintptr_t Actors = 0x00A0;
};

struct AActor
{
    static const uintptr_t RootComponent = 0x160;
    static const uintptr_t Children = 0x150;
};

struct USceneComponent
{
    static const uintptr_t RelativeLocation = 0xF8;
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

struct APawn
{
    static const uintptr_t PlayerState = 0x3C0;
};

struct APlayerState
{
    static const uintptr_t PlayerName = 0x3A8;
};

struct AAthenaCharacter
{
    static const uintptr_t WieldedItemComponent = 0x870;
    static const uintptr_t HealthComponent = 0x8A0;
    static const uintptr_t ActionStateCreatorDefinition = 0x7c0;
};

struct UHealthComponent
{
    static const uintptr_t MaxHealth = 0xD0;
    static const uintptr_t CurrentHealthInfo = 0xD4;
};

struct FCurrentHealthInfo
{
    static const uintptr_t Health = 0x00;
};

struct AAthenaPlayerCharacter
{
    static const uintptr_t CameraFOVWhenSprinting = 0xF50;
};

struct UWieldedItemComponent
{
    static const uintptr_t CurrentlyWieldedItem = 0x2E0;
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
    static const uintptr_t HipFireProjectileShotParams = 0x1C;
    static const uintptr_t AimDownSightsProjectileShotParams = 0x38;
};

struct AthenaGameState
{
    static const uintptr_t ProjectileCooldownService = 0x808;
};

struct ProjectileCooldownServiceSettings
{
    static const uintptr_t ProjectileCooldownTime = 0x38;
};

struct ProjectileCooldownService
{
    static const uintptr_t ProjectileCooldownServiceSettings = 0x3C8;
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
    static const uintptr_t Location = 0x0;
    static const uintptr_t Rotation = 0xC;
    static const uintptr_t FOV = 0x28;
};

// fast death

struct HumanoidActionStateCreatorDefinition
{
    static const uintptr_t LeaveGhostShipParams = 0x920;
    static const uintptr_t DeadParams = 0x870;
};

struct DeadActionStateParams
{
    static const uintptr_t FadeDelay = 0x0;
    static const uintptr_t FadeDuration = 0x4;
    static const uintptr_t FadeEventTimeout = 0x8;
    static const uintptr_t FadeServerTimeout = 0xC;
    static const uintptr_t FadeColour = 0x10;
    static const uintptr_t FadeAudio = 0x20;
    static const uintptr_t DeathCameraBlackFadeDelay = 0x24;
    static const uintptr_t DeathCameraBlackFadeDuration = 0x28;
    static const uintptr_t DeathCameraBlackFadeEventTimeout = 0x2C;
    static const uintptr_t DeathCameraBlackFadeServerTimeout = 0x30;
    static const uintptr_t DeathCameraBlackFadeColour = 0x34;
    static const uintptr_t DeathCameraDelayBeforeEvaporate = 0x44;
    static const uintptr_t DeathCameraFadeAudio = 0x48;
    static const uintptr_t DeathCameraDelay = 0x4C;
    static const uintptr_t PlayerGhostDataAsset = 0x50;
};

struct LeaveGhostShipActionStateParams
{
    static const uintptr_t FadeDelay = 0x0;
    static const uintptr_t FadeDuration = 0x4;
    static const uintptr_t FadeEventTimeout = 0x8;
    static const uintptr_t FadeServerTimeout = 0xC;
    static const uintptr_t FadeColour = 0x10;
    static const uintptr_t FadeAudio = 0x20;
};