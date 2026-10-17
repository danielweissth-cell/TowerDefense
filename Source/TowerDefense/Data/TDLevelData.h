#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TDLevelData.generated.h"

class UTDTowerData;

/** Settings of one level. Assigned to a map in World Settings (ATDWorldSettings::LevelData). */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDLevelData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Lives the player has when the level starts. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level", meta = (ClampMin = "1"))
	int32 StartingLives = 1;

	/** Gold the player has when the level starts. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level", meta = (ClampMin = "0"))
	int32 StartingGold = 0;

	/** Towers the player can build on this level, in build menu order. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Level")
	TArray<TObjectPtr<UTDTowerData>> AvailableTowers;
};
