#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TDGameRulesData.generated.h"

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
};
