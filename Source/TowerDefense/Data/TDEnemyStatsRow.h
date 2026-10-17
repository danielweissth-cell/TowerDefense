#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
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
};
