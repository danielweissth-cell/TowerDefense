#pragma once

#include "CoreMinimal.h"
#include "Towers/TDTowerBase.h"
#include "TDRailgunTower.generated.h"

class UNiagaraSystem;

/**
 * Tower with an instant shot (Railgun): no projectile in flight, the shot reaches the target at once and hits every
 * enemy within SplashRadius (stats row) around it.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDRailgunTower : public ATDTowerBase
{
	GENERATED_BODY()

public:
	ATDRailgunTower();

	/** Enemies hit by the last shot (for the debug overlay). */
	int32 GetLastHitCount() const { return LastHitCount; }

protected:
	virtual void BeginPlay() override;

	virtual void Fire(ATDEnemyBase* Target) override;

	/** Scaled along X from the muzzle to the target for a moment after each shot. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower|Railgun")
	TObjectPtr<USceneComponent> TrailRoot;

	/** The trail model under TrailRoot: set it in the Blueprint so that it starts at the origin and runs along X. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower|Railgun")
	TObjectPtr<UStaticMeshComponent> TrailMesh;

	/** Length of the trail mesh along X at scale 1, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Railgun", meta = (ClampMin = "1"))
	float TrailMeshLength = 100.0f;

	/** How long the trail stays visible, seconds. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Railgun", meta = (ClampMin = "0.01"))
	float TrailDuration = 0.12f;

	/** Played on every enemy the shot hits. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Railgun")
	TObjectPtr<UNiagaraSystem> HitEffect;

private:
	void HideTrail();

	FTimerHandle TrailTimerHandle;

	int32 LastHitCount = 0;
};
