#pragma once

#include "CoreMinimal.h"
#include "Combat/TDDamageInfo.h"
#include "Combat/TDStatusEffectSpec.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "TDProjectile.generated.h"

class ATDEnemyBase;
class ATDProjectile;
class UNiagaraSystem;
class USoundBase;
class UStaticMeshComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnProjectileFinished, ATDProjectile* /*Projectile*/);

/** Flight and hit settings a tower gives its projectile (from the tower's stats row). */
USTRUCT()
struct TOWERDEFENSE_API FTDProjectileParams
{
	GENERATED_BODY()

	/** Flight speed, cm/s. Horizontal speed for arcing projectiles. */
	UPROPERTY()
	float Speed = 0.0f;

	/** Area damage radius around the impact point, cm. 0 = only the target is hit. */
	UPROPERTY()
	float SplashRadius = 0.0f;

	/** Area damage hits only enemies with any of these tags (the targets of the tower). */
	UPROPERTY()
	FGameplayTagContainer AffectedEnemyTags;

	/** Status effects applied to every enemy the projectile damages. */
	UPROPERTY()
	TArray<FTDStatusEffectSpec> OnHitEffects;
};

/**
 * Homing projectile: flies to its target and deals damage on arrival.
 * If the target dies first, it flies to the target's last position and disappears without damage
 * (with a SplashRadius it still deals area damage there).
 * A direct hit (no SplashRadius) can be dodged (ATDEnemyBase::TryEvade): the projectile then flies on past the target
 * and disappears without damage or hit effect.
 * Created only through UTDSpawnSubsystem, which calls Initialize before BeginPlay.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDProjectile : public AActor
{
	GENERATED_BODY()

public:
	ATDProjectile();

	/** Must be called before BeginPlay. */
	void Initialize(ATDEnemyBase* InTarget, const FTDDamageInfo& InDamageInfo, const FTDProjectileParams& InParams);

	virtual void Tick(float DeltaSeconds) override;

	/** Broadcast once when the projectile hits or reaches the lost target's position. */
	FTDOnProjectileFinished OnFinished;

protected:
	/** Moves the projectile one frame. Homing flight to the target by default. */
	virtual void UpdateFlight(float DeltaSeconds);

	/** Deals the damage (area around ImpactLocation, or DirectTarget only) and finishes the projectile. */
	void Impact(const FVector& ImpactLocation, ATDEnemyBase* DirectTarget);

	ATDEnemyBase* GetTarget() const { return Target.Get(); }

	const FTDProjectileParams& GetParams() const { return Params; }

private:
	void ApplySplashDamage(const FVector& ImpactLocation) const;

	/** Damages one enemy and applies the on-hit effects if it survives. */
	void HitEnemy(ATDEnemyBase* Enemy) const;

	void Finish();

	/** Flies straight on after a dodged hit, then finishes. */
	void UpdateMissFlight(float DeltaSeconds);

protected:
	/** Its X axis points along the flight direction. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Projectile")
	TObjectPtr<USceneComponent> Root;

	/** Visual only. Rotate it in the Blueprint if the model does not point along X. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Projectile")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Played where a projectile without area damage arrives. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile")
	TObjectPtr<UNiagaraSystem> HitEffect;

	/** Played where area damage lands, scaled by SplashRadius / SplashEffectRadius. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile")
	TObjectPtr<UNiagaraSystem> SplashEffect;

	/** Played with HitEffect. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile|Audio")
	TObjectPtr<USoundBase> HitSound;

	/** Played with SplashEffect. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile|Audio")
	TObjectPtr<USoundBase> SplashSound;

	/** How far a dodged projectile flies on past the target before it disappears, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile", meta = (ClampMin = "0"))
	float MissFlightDistance = 150.0f;

	/** Area damage radius SplashEffect is made for at scale 1, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile", meta = (ClampMin = "1"))
	float SplashEffectRadius = 100.0f;

private:
	TWeakObjectPtr<ATDEnemyBase> Target;

	FTDDamageInfo DamageInfo;

	FTDProjectileParams Params;

	/** Last known aim point of the target; used after the target is gone. */
	FVector TargetLocation = FVector::ZeroVector;

	/** Cm still to fly after a dodged hit; above 0 only while missing. */
	float MissDistanceLeft = 0.0f;

	bool bIsFinished = false;
};
