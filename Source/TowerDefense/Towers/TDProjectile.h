#pragma once

#include "CoreMinimal.h"
#include "Combat/TDDamageInfo.h"
#include "GameFramework/Actor.h"
#include "TDProjectile.generated.h"

class ATDEnemyBase;
class ATDProjectile;
class UStaticMeshComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnProjectileFinished, ATDProjectile* /*Projectile*/);

/**
 * Homing projectile: flies to its target and deals damage on arrival.
 * If the target dies first, it flies to the target's last position and disappears without damage.
 * Created only through UTDSpawnSubsystem, which calls Initialize before BeginPlay.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDProjectile : public AActor
{
	GENERATED_BODY()

public:
	ATDProjectile();

	/** Must be called before BeginPlay. */
	void Initialize(ATDEnemyBase* InTarget, const FTDDamageInfo& InDamageInfo, float InSpeed);

	virtual void Tick(float DeltaSeconds) override;

	/** Broadcast once when the projectile hits or reaches the lost target's position. */
	FTDOnProjectileFinished OnFinished;

private:
	void Finish();

protected:
	/** Visual only. Its X axis points along the flight direction. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Projectile")
	TObjectPtr<UStaticMeshComponent> Mesh;

private:
	TWeakObjectPtr<ATDEnemyBase> Target;

	FTDDamageInfo DamageInfo;

	/** Last known aim point of the target; used after the target is gone. */
	FVector TargetLocation = FVector::ZeroVector;

	/** cm/s */
	float Speed = 0.0f;

	bool bIsFinished = false;
};
