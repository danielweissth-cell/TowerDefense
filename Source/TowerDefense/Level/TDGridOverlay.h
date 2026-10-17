#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDGridOverlay.generated.h"

class UInstancedStaticMeshComponent;

/**
 * Build mode cell highlight: free cells in one color, unavailable cells in another.
 * One instanced mesh per color, so the whole grid is two draw calls. Mesh and materials are set in the Blueprint.
 * Spawned at runtime through UTDSpawnSubsystem, never placed on a map.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDGridOverlay : public AActor
{
	GENERATED_BODY()

public:
	ATDGridOverlay();

	/** Rebuilds the highlight from the current state of the build grid. */
	void Refresh();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void HandleCellChanged(FIntPoint Cell);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Grid")
	TObjectPtr<UInstancedStaticMeshComponent> FreeCells;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Grid")
	TObjectPtr<UInstancedStaticMeshComponent> BlockedCells;

	/** Size of the drawn tile relative to the cell, so neighboring tiles have a visible gap. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Grid", meta = (ClampMin = "0.1", ClampMax = "1"))
	float TileFraction = 0.9f;

	/** Height of the tiles above the ground, so they are not hidden by it, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Grid", meta = (ClampMin = "0"))
	float TileHeight = 6.0f;

	/** Size of the tile mesh at scale 1, cm (the engine Plane is 100). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Grid", meta = (ClampMin = "1"))
	float TileMeshSize = 100.0f;
};
