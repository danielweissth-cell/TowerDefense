#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "TDTowerData.generated.h"

class ATDProjectile;
class ATDTowerBase;
struct FTDTowerStatsRow;

/** Describes one tower type: which actor to spawn, whom it can shoot and where its balance numbers are. */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDTowerData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Balance row of this tower, or nullptr if the row is not set or missing. */
	const FTDTowerStatsRow* FindStats() const;

	/** Blueprint with the tower's look. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower")
	TSubclassOf<ATDTowerBase> TowerClass;

	/** Blueprint of the projectile the tower fires. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower")
	TSubclassOf<ATDProjectile> ProjectileClass;

	/** Damage.* tag of the tower's hits. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower", meta = (Categories = "Damage"))
	FGameplayTag DamageType;

	/** The tower attacks enemies that have any of these tags (Enemy.Ground, Enemy.Air). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower", meta = (Categories = "Enemy"))
	FGameplayTagContainer TargetableEnemyTags;

	/** Row in DT_TowerStats with range, damage and other balance numbers. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower", meta = (RowType = "/Script/TowerDefense.TDTowerStatsRow"))
	FDataTableRowHandle StatsRow;
};
