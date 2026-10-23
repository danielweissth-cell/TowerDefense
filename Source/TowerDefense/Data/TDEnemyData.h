#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "TDEnemyData.generated.h"

class ATDEnemyBase;
struct FTDEnemyStatsRow;

/** Describes one enemy type: which actor to spawn and where its balance numbers are. */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDEnemyData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Balance row of this enemy, or nullptr if the row is not set or missing. */
	const FTDEnemyStatsRow* FindStats() const;

	/** Blueprint with the enemy's look (mesh, effects). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Enemy")
	TSubclassOf<ATDEnemyBase> EnemyClass;

	/** Enemy.* tags: ground or air, boss, armored. Towers choose targets by them. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Enemy", meta = (Categories = "Enemy"))
	FGameplayTagContainer EnemyTags;

	/** Row in DT_EnemyStats with speed, lives cost and other balance numbers. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Enemy", meta = (RowType = "/Script/TowerDefense.TDEnemyStatsRow"))
	FDataTableRowHandle StatsRow;

	/** Enemy this one releases while alive (the mothership's drones); they go on along its route. Empty = none. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UTDEnemyData> SpawnedEnemy;
};
