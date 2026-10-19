#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "Towers/TDTargetingMode.h"
#include "TDTowerData.generated.h"

class ATDProjectile;
class ATDTowerBase;
class UTexture2D;
struct FTDTowerStatsRow;

/** Describes one tower type: which actor to spawn, whom it can shoot and where the balance numbers of its levels are. */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDTowerData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Balance row of a level (0 = first), or nullptr if it is not set or missing. */
	const FTDTowerStatsRow* FindStats(int32 LevelIndex) const;

	int32 GetLevelCount() const { return Levels.Num(); }

	/** Tower name shown to the player. Pick an ST_Towers entry. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower")
	FText DisplayName;

	/** Picture of the tower in the build menu and the tower panel (T_Icon_Tower_*). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UTexture2D> Icon;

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

	/** Targeting mode of a newly built tower. The player can change it. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower")
	ETDTargetingMode DefaultTargetingMode = ETDTargetingMode::First;

	/** Rows in DT_TowerStats, one per level: cost, range, damage and other balance numbers. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tower", meta = (RowType = "/Script/TowerDefense.TDTowerStatsRow"))
	TArray<FDataTableRowHandle> Levels;
};
