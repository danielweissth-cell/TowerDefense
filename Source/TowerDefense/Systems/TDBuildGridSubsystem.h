#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDBuildGridSubsystem.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnGridCellChanged, FIntPoint /*Cell*/);

/** State of one build grid cell. */
USTRUCT()
struct FTDGridCell
{
	GENERATED_BODY()

	/** Road, obstacle or castle: nothing can ever be built here. */
	bool bIsBlocked = false;

	/** Sea: buildable, but a tower here gets an island under it. */
	bool bIsWater = false;

	/** Tower standing on the cell, if any. */
	UPROPERTY()
	TWeakObjectPtr<AActor> Occupant;
};

/**
 * Build grid of the level. Area comes from ATDWorldSettings, cell size from UTDProjectSettings.
 * Road and obstacle cells are blocked automatically when the level starts (DECISIONS #55).
 * Maps are flat: the ground height of every cell is GridOrigin.Z.
 */
UCLASS()
class TOWERDEFENSE_API UTDBuildGridSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	bool IsValidCell(const FIntPoint& Cell) const;

	/** Cell under a world location. Returns false outside the grid. */
	bool WorldToCell(const FVector& WorldLocation, FIntPoint& OutCell) const;

	/** Center of the cell on the ground. */
	FVector GetCellCenter(const FIntPoint& Cell) const;

	/** True if the cell is inside the grid, not blocked and not occupied. */
	bool CanBuildAt(const FIntPoint& Cell) const;

	bool IsBlocked(const FIntPoint& Cell) const;

	bool IsWater(const FIntPoint& Cell) const;

	AActor* GetOccupant(const FIntPoint& Cell) const;

	/** Puts an actor (tower) on a free cell, or clears the cell with nullptr. */
	void SetOccupant(const FIntPoint& Cell, AActor* Occupant);

	const FIntPoint& GetGridSize() const { return GridSize; }

	float GetCellSize() const { return CellSize; }

	/** Height of the (flat) ground under the grid. */
	float GetGroundHeight() const { return GridOrigin.Z; }

	/**
	 * Reads the grid from World Settings again and recalculates the blocked cells (the level editor after it rebuilt
	 * the map). Broadcasts OnCellChanged with FIntPoint::NoneValue.
	 */
	void Reinitialize();

	/** Broadcast when a cell's occupant changes (NoneValue: the whole grid changed). */
	FTDOnGridCellChanged OnCellChanged;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	int32 ToIndex(const FIntPoint& Cell) const { return Cell.Y * GridSize.X + Cell.X; }

	void BlockRoadCells();

	void BlockObstacleCells();

	void MarkWaterCells(const TArray<FIntPoint>& WaterCells);

	void BlockCells(const TArray<FIntPoint>& BlockedCells);

	FVector GridOrigin = FVector::ZeroVector;

	FIntPoint GridSize = FIntPoint::ZeroValue;

	float CellSize = 0.0f;

	UPROPERTY()
	TArray<FTDGridCell> Cells;
};
