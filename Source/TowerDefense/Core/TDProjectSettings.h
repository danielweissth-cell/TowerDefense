#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "TDProjectSettings.generated.h"

class USoundClass;
class UTDAudioData;
class USoundMix;
class UTDEraData;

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

	/** Build grid of a player's own level, cells along X (toward the headquarters) and Y; same as the campaign maps. */
	UPROPERTY(Config, EditAnywhere, Category = "Custom Levels", meta = (ClampMin = "4"))
	FIntPoint CustomLevelGridSize = FIntPoint(20, 12);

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
