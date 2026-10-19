#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TDAudioData.generated.h"

class USoundBase;

/**
 * Sounds of game events that do not belong to one tower, projectile or enemy (DA_Audio).
 * Set in Project Settings -> Game -> TD -> Audio Data. Every sound uses SCL_Effects for the volume slider.
 */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDAudioData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> WaveStartSound;

	/** An enemy reached the castle and took lives. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> CastleHitSound;

	/** Gold for a killed enemy. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> GoldRewardSound;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> BuildSound;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> UpgradeSound;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> SellSound;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> VictorySound;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio")
	TObjectPtr<USoundBase> DefeatSound;

	/** Frequent combat sounds get a random pitch within +-this fraction, so repeats do not sound identical. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Audio", meta = (ClampMin = "0", ClampMax = "0.5"))
	float PitchVariation = 0.06f;
};
