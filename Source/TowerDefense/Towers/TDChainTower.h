#pragma once

#include "CoreMinimal.h"
#include "Towers/TDTowerBase.h"
#include "TDChainTower.generated.h"

class UMaterialInterface;
class UNiagaraSystem;
class UStaticMesh;

/**
 * Tower with chain lightning (Tesla): no projectile, it hits the target at once and then jumps to the nearest enemy
 * not hit yet within ChainRange, up to ChainJumps times, the damage weakening by ChainFalloff each jump (stats row).
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDChainTower : public ATDTowerBase
{
	GENERATED_BODY()

public:
	/** Enemies hit by the last lightning, the target included (for the debug overlay). */
	int32 GetLastHitCount() const { return LastHitCount; }

protected:
	virtual void Fire(ATDEnemyBase* Target) override;

	/** One arc of the lightning between two points: centered on its origin, length along X. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Chain")
	TObjectPtr<UStaticMesh> ArcMesh;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Chain")
	TObjectPtr<UMaterialInterface> ArcMaterial;

	/** Length of the arc mesh along X at scale 1, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Chain", meta = (ClampMin = "1"))
	float ArcMeshLength = 100.0f;

	/** Scale of the arc across its length. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Chain", meta = (ClampMin = "0.01"))
	float ArcThickness = 0.06f;

	/** How long the lightning stays visible, seconds. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Chain", meta = (ClampMin = "0.01"))
	float ArcDuration = 0.15f;

	/** Played on every enemy the lightning hits. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Chain")
	TObjectPtr<UNiagaraSystem> HitEffect;

private:
	/** Shows the arcs between the points one after another. */
	void ShowArcs(const TArray<FVector>& Points);

	void HideArcs();

	/** Created on first use and reused; as many as the longest chain so far. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> ArcComponents;

	FTimerHandle ArcTimerHandle;

	int32 LastHitCount = 0;
};
