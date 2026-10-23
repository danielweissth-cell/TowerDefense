#pragma once

#include "CoreMinimal.h"
#include "GameFramework/WorldSettings.h"
#include "TDWorldSettings.generated.h"

class UTDLevelData;

/** Per-map settings. Selected as the project's World Settings class in DefaultEngine.ini. */
UCLASS()
class TOWERDEFENSE_API ATDWorldSettings : public AWorldSettings
{
	GENERATED_BODY()

public:
	UTDLevelData* GetLevelData() const { return LevelData; }

	const FVector& GetGridOrigin() const { return GridOrigin; }

	const FIntPoint& GetGridSize() const { return GridSize; }

	const TArray<FIntPoint>& GetWaterCells() const { return WaterCells; }

protected:
	/** Starting lives and other settings of the level on this map. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "TD|Level")
	TObjectPtr<UTDLevelData> LevelData;

	/** Corner of the build grid with the smallest X and Y; Z is the ground height. */
	UPROPERTY(EditInstanceOnly, Category = "TD|Build Grid")
	FVector GridOrigin = FVector::ZeroVector;

	/** Number of cells along X and Y. Cell size is in Project Settings -> TD. */
	UPROPERTY(EditInstanceOnly, Category = "TD|Build Grid", meta = (ClampMin = "0"))
	FIntPoint GridSize = FIntPoint::ZeroValue;

	/** Cells of the sea inside the grid: buildable, a tower there stands on an island. Filled by the level builder. */
	UPROPERTY(EditInstanceOnly, Category = "TD|Build Grid")
	TArray<FIntPoint> WaterCells;
};
