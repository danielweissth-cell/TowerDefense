#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "TDProjectSettings.generated.h"

class USoundClass;
class UTDAudioData;
class USoundMix;
class AGameModeBase;
class ATDCastle;
class UTDEraData;
class UWorld;

/** Project-wide settings shared by all levels. Edit in Project Settings -> Game -> TD. */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "TD"))
class TOWERDEFENSE_API UTDProjectSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	/** Eras in play order (DECISIONS #77). Their assets live in /Game/TD/Data, which is always cooked. */
	UPROPERTY(Config, EditAnywhere, Category = "Progress")
	TArray<TSoftObjectPtr<UTDEraData>> Eras;

	/** Save slots for the player's own levels (level editor). */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelSlots = 5;

	/** Map the player's own levels are built on at run time (its World Settings: Is Custom Level Map). */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	TSoftObjectPtr<UWorld> CustomLevelMap;

	/** Headquarters actor of a custom level (enemies reaching it cost lives); its look comes from the era theme. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	TSoftClassPtr<ATDCastle> CustomLevelCastleClass;

	/** Height of the road routes above the ground, cm. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	float CustomLevelRoadHeight = 5.0f;

	/** Height of the air route flyers take (over the first road), cm. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	float CustomLevelAirHeight = 400.0f;

	/** How far the ground stretches around the board, cm. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "0"))
	float CustomLevelOuterGroundWidth = 3000.0f;

	/** Board size of a new custom level, cells along X (toward the headquarters) and Y; same as the campaign maps. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "4"))
	FIntPoint CustomLevelGridSize = FIntPoint(20, 12);

	/** Board sizes the player can pick for a custom level. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	TArray<FIntPoint> CustomLevelGridSizes = {FIntPoint(12, 8), FIntPoint(16, 10), FIntPoint(20, 12), FIntPoint(28, 16)};

	/** Starting gold the level settings allow, and the step of their -/+ buttons. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "0"))
	int32 CustomLevelMinGold = 100;

	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "0"))
	int32 CustomLevelMaxGold = 2000;

	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelGoldStep = 25;

	/** Starting lives the level settings allow (the -/+ buttons step by one). */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelMinLives = 1;

	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelMaxLives = 50;

	/** Longest level name the player can type, characters. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelNameMaxLength = 24;

	/** Waves a custom level may have. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelMaxWaves = 30;

	/** Enemy groups a wave of a custom level may have. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelMaxWaveGroups = 4;

	/** Enemies a group of a custom level wave may have. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelMaxGroupCount = 50;

	/** Enemies a new group starts with. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "1"))
	int32 CustomLevelNewGroupCount = 5;

	/** Seconds between enemies of a group the player picks from (often, normal, rarely). */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	TArray<float> CustomLevelSpawnIntervals = {0.5f, 1.0f, 2.0f};

	/** Step and limit of a group's start delay, seconds. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "0.1"))
	float CustomLevelStartDelayStep = 1.0f;

	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "0"))
	float CustomLevelMaxStartDelay = 30.0f;

	/** Game mode of the level editor on the custom level map (no waves; editor controller and HUD). */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels")
	TSoftClassPtr<AGameModeBase> CustomLevelEditorGameMode;

	/** Side of one build grid cell, cm (DECISIONS #54). */
	UPROPERTY(Config, EditAnywhere, Category = "Build Grid", meta = (ClampMin = "50"))
	float GridCellSize = 200.0f;

	/** Frame rate limit in menus and while paused: saves battery where nothing moves (DECISIONS #76). */
	UPROPERTY(Config, EditAnywhere, Category = "Frame Rate", meta = (ClampMin = "15"))
	float MenuMaxFPS = 30.0f;

	/** Frame rate limit while playing a level. */
	UPROPERTY(Config, EditAnywhere, Category = "Frame Rate", meta = (ClampMin = "15"))
	float GameplayMaxFPS = 60.0f;

	/** Sound mix that applies the volume settings. Its assets live in /Game/TD/Audio, which is always cooked. */
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TSoftObjectPtr<USoundMix> SettingsSoundMix;

	/** Sound class of music, controlled by the music volume setting. */
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TSoftObjectPtr<USoundClass> MusicSoundClass;

	/** Sound class of game sounds, controlled by the effects volume setting. */
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TSoftObjectPtr<USoundClass> EffectsSoundClass;

	/** Sounds of game events (DA_Audio). Lives in /Game/TD/Data, which is always cooked. */
	UPROPERTY(Config, EditAnywhere, Category = "Audio")
	TSoftObjectPtr<UTDAudioData> AudioData;
};
