#pragma once

#include "CoreMinimal.h"
#include "Towers/TDTowerBase.h"
#include "TDBeamTower.generated.h"

class UNiagaraSystem;

/**
 * Tower with a continuous beam (Laser): no projectile, every FireInterval it damages the target directly, and the
 * damage grows while it keeps the same target (BeamRampPerHit up to BeamMaxMultiplier in the stats row).
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDBeamTower : public ATDTowerBase
{
	GENERATED_BODY()

public:
	ATDBeamTower();

	virtual void Tick(float DeltaSeconds) override;

	/** Current damage multiplier on the current target (1 = no ramp yet). */
	float GetBeamMultiplier() const { return BeamMultiplier; }

protected:
	virtual void BeginPlay() override;

	virtual void Fire(ATDEnemyBase* Target) override;

	virtual void HandleTargetChanged(ATDEnemyBase* NewTarget) override;

	/** Scaled along X from the muzzle to the target. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower|Beam")
	TObjectPtr<USceneComponent> BeamRoot;

	/** The beam model under BeamRoot: set it in the Blueprint so that it starts at the origin and runs along X. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower|Beam")
	TObjectPtr<UStaticMeshComponent> BeamMesh;

	/** Length of the beam mesh along X at scale 1, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Beam", meta = (ClampMin = "1"))
	float BeamMeshLength = 100.0f;

	/** Played on the target at every hit. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Beam")
	TObjectPtr<UNiagaraSystem> HitEffect;

private:
	void SetBeamVisible(bool bVisible);

	/** The last enemy the beam hit; the ramp goes on only while it stays the target. */
	TWeakObjectPtr<ATDEnemyBase> RampTarget;

	float BeamMultiplier = 1.0f;

	/** The beam shows only after a hit and until the target is lost or the turret looks away. */
	bool bIsBeamOn = false;
};
