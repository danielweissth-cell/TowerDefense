#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "TDEnemyStatsRow.generated.h"

/** Balance numbers of one enemy type. Rows live in DT_EnemyStats. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDEnemyStatsRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy", meta = (ClampMin = "1"))
	float MaxHealth = 1.0f;

	/** Movement speed along the route, cm/s. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy", meta = (ClampMin = "0"))
	float MoveSpeed = 0.0f;

	/** Lives the player loses when this enemy reaches the castle. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy", meta = (ClampMin = "0"))
	int32 LivesCost = 0;

	/** Gold the player gets for killing this enemy. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy", meta = (ClampMin = "0"))
	int32 GoldReward = 0;

	/** Spawner (SpawnedEnemy in the enemy data): seconds between releases of new enemies. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy|Spawner", meta = (ClampMin = "0"))
	float SpawnInterval = 0.0f;

	/** Spawner: enemies released each time. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy|Spawner", meta = (ClampMin = "0"))
	int32 SpawnCount = 0;

	/** Energy shield that takes damage before health (after resistances). 0 = no shield. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy|Shield", meta = (ClampMin = "0"))
	float MaxShield = 0.0f;

	/** Seconds without any damage before the shield starts to recover. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy|Shield", meta = (ClampMin = "0"))
	float ShieldRegenDelay = 0.0f;

	/** Shield points recovered per second once it recovers. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy|Shield", meta = (ClampMin = "0"))
	float ShieldRegenPerSecond = 0.0f;

	/** If above 0, the shield is filled up again every this many seconds (the mothership), whatever damage it took. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy|Shield", meta = (ClampMin = "0"))
	float ShieldRestoreInterval = 0.0f;

	/**
	 * Fraction of damage the enemy ignores, per Damage.* type: Damage.Physical 0.5 halves arrows and bolts (armor).
	 * Types not listed deal full damage.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy",
		meta = (Categories = "Damage", ClampMin = "0", ClampMax = "1"))
	TMap<FGameplayTag, float> DamageResistances;

	/**
	 * Chance (0..1) to dodge a direct projectile hit: no damage and no on-hit effects. Area damage, beams, chain
	 * lightning, fields and the railgun always hit.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy", meta = (ClampMin = "0", ClampMax = "1"))
	float EvasionChance = 0.0f;
};
