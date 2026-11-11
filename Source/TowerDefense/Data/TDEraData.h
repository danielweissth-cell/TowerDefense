#pragma once

#include "CoreMinimal.h"
#include "Data/TDCustomLevelTheme.h"
#include "Data/TDEraLook.h"
#include "Engine/DataAsset.h"
#include "TDEraData.generated.h"

class USoundBase;
class UTDEnemyData;
class UTDLevelData;

/** One era of the game (Middle Ages, modern times, future): its name and its levels in play order. */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDEraData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Era name shown to the player. Pick an ST_Levels entry. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Era")
	FText DisplayName;

	/** Levels in play order; each opens after the previous one is won. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Era")
	TArray<TObjectPtr<UTDLevelData>> Levels;

	/** Looping music of this era's levels. Must use SCL_Music for the volume slider. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Era")
	TObjectPtr<USoundBase> BattleMusic;

	/** Enemies of the era the level editor offers for waves, in palette order. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Era")
	TArray<TObjectPtr<UTDEnemyData>> Enemies;

	/** Mood of the era's levels (campaign and the player's own): light, sky, fog, post process. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Era")
	FTDEraLook Look;

	/** Look of the player's own levels of this era (level editor). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Era")
	FTDCustomLevelTheme CustomLevelTheme;
};
