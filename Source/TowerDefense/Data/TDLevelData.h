#pragma once

#include "CoreMinimal.h"
#include "Data/TDWaveTypes.h"
#include "Towers/TDTowerPart.h"
#include "Engine/DataAsset.h"
#include "TDLevelData.generated.h"

class UTDTowerData;
class UTDTutorialData;
class UWorld;

/** Settings of one level. Assigned to a map in World Settings (ATDWorldSettings::LevelData). */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDLevelData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Stars for a victory with LivesLeft lives (DECISIONS #77): 3, 2 or 1. */
	int32 GetStarsForLives(int32 LivesLeft) const;

	/** Level name shown to the player. Pick an ST_Levels entry. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	FText DisplayName;

	/** Map of the level. Every level map must be listed in Project Settings > Packaging > Maps to Cook. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	TSoftObjectPtr<UWorld> Map;

	/** Lives left needed for three stars. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Stars", meta = (ClampMin = "1"))
	int32 ThreeStarMinLives = 1;

	/** Lives left needed for two stars. Any victory gives one star. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Stars", meta = (ClampMin = "1"))
	int32 TwoStarMinLives = 1;

	/** Lives the player has when the level starts. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level", meta = (ClampMin = "1"))
	int32 StartingLives = 1;

	/** Gold the player has when the level starts. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level", meta = (ClampMin = "0"))
	int32 StartingGold = 0;

	/** Towers the player can build on this level, in build menu order. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	TArray<TObjectPtr<UTDTowerData>> AvailableTowers;

	/** Waves in order. The first starts on the player's command, the next ones after TimeBetweenWaves. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	TArray<FTDWave> Waves;

	/** Countdown between the end of a wave and the automatic start of the next one, seconds. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level", meta = (ClampMin = "0"))
	float TimeBetweenWaves = 0.0f;

	/**
	 * Island under a tower built on a water cell (ATDWorldSettings::WaterCells). Visual only. Its top is at the ground
	 * height; Scale is absolute here (not multiplied by the tower's BodyScale), so every island has the same size.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	FTDTowerPart WaterFoundation;

	/** Hints shown the first time the level is played. Empty = no tutorial. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	TObjectPtr<UTDTutorialData> Tutorial;
};
