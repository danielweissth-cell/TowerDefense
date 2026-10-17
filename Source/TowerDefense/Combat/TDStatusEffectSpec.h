#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TDStatusEffectSpec.generated.h"

/**
 * One status effect a hit applies (slow, burning...). What it does is described by data, not by its tag:
 * a slow has MoveSpeedMultiplier < 1, burning has DamagePerSecond and DamageType = Damage.Fire.
 */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDStatusEffectSpec
{
	GENERATED_BODY()

	/** Status.* tag: names the effect, shows on the enemy as a gameplay tag and picks its tint. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Status", meta = (Categories = "Status"))
	FGameplayTag EffectTag;

	/** Seconds. A new hit refreshes the effect instead of stacking it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Status", meta = (ClampMin = "0"))
	float Duration = 0.0f;

	/** Movement speed is multiplied by this while the effect lasts: 0.6 = 40% slower. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Status", meta = (ClampMin = "0", ClampMax = "1"))
	float MoveSpeedMultiplier = 1.0f;

	/** Damage over time while the effect lasts. Reduced by the resistance to DamageType. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Status", meta = (ClampMin = "0"))
	float DamagePerSecond = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Status", meta = (Categories = "Damage"))
	FGameplayTag DamageType;
};
