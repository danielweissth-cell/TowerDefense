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
};
