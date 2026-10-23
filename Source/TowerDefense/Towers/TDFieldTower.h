#pragma once

#include "CoreMinimal.h"
#include "Towers/TDTowerBase.h"
#include "TDFieldTower.generated.h"

/**
 * Tower with a field around it (Stasis field): every FireInterval it applies its on-hit effects (a strong slow) and
 * Damage, if any, to every enemy within its range. It does not pick one target, so it has no targeting modes.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDFieldTower : public ATDTowerBase
{
	GENERATED_BODY()

public:
	ATDFieldTower();

	virtual bool HasTargetingModes() const override { return false; }

	/** Enemies caught by the last pulse (for the debug overlay). */
	int32 GetLastHitCount() const { return LastHitCount; }

protected:
	virtual void BeginPlay() override;

	virtual void Fire(ATDEnemyBase* Target) override;

	/** Shows the area of the field; scaled on the ground plane to the attack range. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower|Field")
	TObjectPtr<UStaticMeshComponent> FieldMesh;

	/** Radius of the field mesh at scale 1, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Field", meta = (ClampMin = "1"))
	float FieldMeshRadius = 50.0f;

private:
	void UpdateFieldSize();

	int32 LastHitCount = 0;
};
