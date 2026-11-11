#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TDGameRulesData.generated.h"

class UTDEnemyData;

/** Balance rules shared by all levels. Referenced from BP_TDGameMode (DECISIONS #59). */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDGameRulesData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	/** Part of the gold invested in a tower (build + upgrades) returned when it is sold. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Economy", meta = (ClampMin = "0", ClampMax = "1"))
	float SellRefundRatio = 0.0f;

	/** Gold for each second left on the countdown when the player calls the next wave early. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Economy", meta = (ClampMin = "0"))
	int32 EarlyWaveGoldPerSecond = 0;

	/** Game speeds the speed button cycles through, the first one at level start (1 = normal). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Speed", meta = (ClampMin = "0.1"))
	TArray<float> GameSpeeds = {1.0f};

	/** Fan-made content (the secret boss) is in the game. Later switched in the FanMade section. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Fan Made")
	bool bFanMadeContent = true;

	/** Easter egg boss that may come instead of any boss (Enemy.Boss) of a wave. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Fan Made", meta = (EditCondition = "bFanMadeContent"))
	TObjectPtr<UTDEnemyData> SecretBoss;

	/** Chance that a boss of a wave is replaced by the SecretBoss, 0..1. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Fan Made",
		meta = (EditCondition = "bFanMadeContent", ClampMin = "0", ClampMax = "1"))
	float SecretBossChance = 0.0f;
};
