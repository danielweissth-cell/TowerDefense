#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDTowerBase.generated.h"

class ATDEnemyBase;
class UStaticMeshComponent;
class UTDTowerData;

/**
 * Tower that picks a target from the living enemies (DECISIONS #51) and turns its turret to it.
 * Ticks only while it has a target (DECISIONS #53).
 * Created only through UTDSpawnSubsystem, which calls Initialize before BeginPlay.
 * A preview tower (build mode ghost) only shows the model: no targeting, no collision.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDTowerBase : public AActor
{
	GENERATED_BODY()

public:
	ATDTowerBase();

	/** Sets the tower type. Must be called before BeginPlay. */
	void Initialize(UTDTowerData* InTowerData, bool bInIsPreview);

	virtual void Tick(float DeltaSeconds) override;

	UTDTowerData* GetTowerData() const { return TowerData; }

	/** Attack radius on the ground plane, cm. */
	float GetRange() const { return Range; }

	ATDEnemyBase* GetCurrentTarget() const { return CurrentTarget.Get(); }

	bool IsPreview() const { return bIsPreview; }

	/** Build grid cell the tower stands on. */
	const FIntPoint& GetGridCell() const { return GridCell; }

	void SetGridCell(const FIntPoint& InGridCell) { GridCell = InGridCell; }

protected:
	virtual void BeginPlay() override;

private:
	/** Picks the enemy closest to the castle among those in range that the tower can attack. */
	void UpdateTarget();

	ATDEnemyBase* FindBestTarget() const;

	bool CanAttack(const ATDEnemyBase* Enemy) const;

	void SetCurrentTarget(ATDEnemyBase* NewTarget);

	/** True when the turret points at the target within FireAngleTolerance. */
	bool IsAimedAt(const ATDEnemyBase* Target) const;

	void Fire(ATDEnemyBase* Target);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	/** Rotates around Z toward the target. Its X axis is the aiming direction. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<USceneComponent> TurretPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UStaticMeshComponent> TurretMesh;

	/** Projectiles start here. Place it at the end of the turret in the Blueprint. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<USceneComponent> Muzzle;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UTDTowerData> TowerData;

	/** How often the tower looks for a better target, seconds. Not balance: affects only responsiveness and cost. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower", meta = (ClampMin = "0.02"))
	float TargetSearchInterval = 0.2f;

	/** The tower fires only when the turret is turned to the target within this angle, degrees. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower", meta = (ClampMin = "0", ClampMax = "180"))
	float FireAngleTolerance = 10.0f;

private:
	TWeakObjectPtr<ATDEnemyBase> CurrentTarget;

	FIntPoint GridCell = FIntPoint::NoneValue;

	/** Level index into UTDTowerData::Levels. */
	int32 LevelIndex = 0;

	bool bIsPreview = false;

	FTimerHandle TargetSearchTimerHandle;

	/** Cached from the stats row. */
	float Range = 0.0f;
	float TurnSpeed = 0.0f;
	float Damage = 0.0f;
	float FireInterval = 0.0f;
	float ProjectileSpeed = 0.0f;

	/** World time when the tower may fire again. */
	double NextFireTime = 0.0;
};
