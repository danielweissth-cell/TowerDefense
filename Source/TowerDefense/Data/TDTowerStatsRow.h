#pragma once

#include "CoreMinimal.h"
#include "Combat/TDStatusEffectSpec.h"
#include "Engine/DataTable.h"
#include "TDTowerStatsRow.generated.h"

/** Balance numbers of one tower level. Rows live in DT_TowerStats, one row per level (Archers_1, Archers_2...). */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDTowerStatsRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Gold to build (level 1) or to upgrade to this level. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0"))
	int32 Cost = 0;

	/** Attack radius on the ground plane, cm. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0"))
	float Range = 0.0f;

	/** Damage of one projectile. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0"))
	float Damage = 0.0f;

	/** Seconds between shots. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0.05"))
	float FireInterval = 1.0f;

	/** Projectile flight speed, cm/s. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "1"))
	float ProjectileSpeed = 1.0f;

	/** Area damage radius around the impact point, cm. 0 = the projectile hits only its target. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0"))
	float SplashRadius = 0.0f;

	/**
	 * Support aura: towers within Range deal this much more damage (0.2 = +20%). Auras do not stack, the strongest
	 * counts (DECISIONS #78). 0 = no aura.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0"))
	float AuraDamageBonus = 0.0f;

	/** Support aura: towers within Range reach this much farther (0.15 = +15%). Strongest counts, like damage. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0"))
	float AuraRangeBonus = 0.0f;

	/** Beam tower: each hit on the same target multiplies Damage by this much more (0.05 = +5% per hit). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower|Beam", meta = (ClampMin = "0"))
	float BeamRampPerHit = 0.0f;

	/** Beam tower: the damage multiplier stops growing here (3 = triple damage). A new target starts again at 1. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower|Beam", meta = (ClampMin = "1"))
	float BeamMaxMultiplier = 1.0f;

	/** Chain tower: after the target, the lightning jumps to this many more enemies, one after another. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower|Chain", meta = (ClampMin = "0"))
	int32 ChainJumps = 0;

	/** Chain tower: the next enemy must be this close to the previous one, cm. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower|Chain", meta = (ClampMin = "0"))
	float ChainRange = 0.0f;

	/** Chain tower: each jump multiplies the damage by this (0.7 = 30% weaker every jump). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower|Chain", meta = (ClampMin = "0", ClampMax = "1"))
	float ChainFalloff = 1.0f;

	/** Status effects every hit applies (slow, burning). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TArray<FTDStatusEffectSpec> OnHitEffects;

	/** Turret rotation speed, degrees per second. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "1"))
	float TurnSpeed = 1.0f;
};
