#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDRangeIndicator.generated.h"

class UStaticMeshComponent;

/**
 * Flat translucent disc showing a tower's attack range (selected tower, build preview).
 * Mesh and material are set in the Blueprint. Spawned at runtime through UTDSpawnSubsystem.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDRangeIndicator : public AActor
{
	GENERATED_BODY()

public:
	ATDRangeIndicator();

	/** Places the disc on the ground around a point. */
	void ShowAt(const FVector& GroundLocation, float Radius);

	void Hide();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Range")
	TObjectPtr<UStaticMeshComponent> Disc;

	/** Radius of the disc mesh at scale 1, cm (the engine Cylinder is 50). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Range", meta = (ClampMin = "1"))
	float MeshRadius = 50.0f;

	/** Height of the disc above the ground, so it is not hidden by it, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Range", meta = (ClampMin = "0"))
	float DiscHeight = 8.0f;

	/** Vertical scale of the disc mesh. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Range", meta = (ClampMin = "0.001"))
	float DiscThicknessScale = 0.01f;
};
