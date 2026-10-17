#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "TDTowerStatsRow.generated.h"

/** Balance numbers of one tower type. Rows live in DT_TowerStats. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDTowerStatsRow : public FTableRowBase
{
	GENERATED_BODY()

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

	/** Turret rotation speed, degrees per second. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "1"))
	float TurnSpeed = 1.0f;
};
