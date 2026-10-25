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

	/** True on the map the player's own levels are built on at run time. */
	bool IsCustomLevelMap() const { return bIsCustomLevelMap; }

	/** Sets the board of a level built at run time (custom levels). Call before the world begins play. */
	void SetRuntimeGrid(const FVector& InGridOrigin, const FIntPoint& InGridSize)
	{
		GridOrigin = InGridOrigin;
		GridSize = InGridSize;
	}

	/** Gives the custom level map the level data built from a save slot. Call before the world begins play. */
	void SetRuntimeLevelData(UTDLevelData* InLevelData) { LevelData = InLevelData; }

	const FVector& GetGridOrigin() const { return GridOrigin; }

	const FIntPoint& GetGridSize() const { return GridSize; }

	const TArray<FIntPoint>& GetWaterCells() const { return WaterCells; }

	const TArray<FIntPoint>& GetBlockedCells() const { return BlockedCells; }

	/** Sets the cells a level built at run time blocks without collision (custom level decorations). */
	void SetRuntimeBlockedCells(const TArray<FIntPoint>& InBlockedCells) { BlockedCells = InBlockedCells; }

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

	/** The player's own levels are built on this map from a save slot (UTDCustomLevelSubsystem). */
	UPROPERTY(EditInstanceOnly, Category = "TD|Level")
	bool bIsCustomLevelMap = false;

	/** Cells of the sea inside the grid: buildable, a tower there stands on an island. Filled by the level builder. */
	UPROPERTY(EditInstanceOnly, Category = "TD|Build Grid")
	TArray<FIntPoint> WaterCells;

	/** Cells closed for building whatever their collision says (low decorations the obstacle probe misses). */
	UPROPERTY(EditInstanceOnly, Category = "TD|Build Grid")
	TArray<FIntPoint> BlockedCells;
};
