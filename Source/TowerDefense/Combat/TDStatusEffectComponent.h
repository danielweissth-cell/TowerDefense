#pragma once

#include "CoreMinimal.h"
#include "Combat/TDStatusEffectSpec.h"
#include "Components/ActorComponent.h"
#include "TDStatusEffectComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTDOnStatusEffectsChanged);

/**
 * Active status effects of an enemy (slow, burning). Effects are refreshed, not stacked:
 * a repeated effect keeps the strongest values and the latest end time.
 * Runs on a timer only while some effect is active.
 */
UCLASS(ClassGroup = "TD", meta = (BlueprintSpawnableComponent))
class TOWERDEFENSE_API UTDStatusEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTDStatusEffectComponent();

	/** Starts or refreshes an effect. Causer gets the credit for damage over time. */
	void ApplyEffect(const FTDStatusEffectSpec& Spec, AActor* Causer);

	void ClearEffects();

	/** Product of the speed multipliers of all active effects (1 = normal speed). */
	float GetMoveSpeedMultiplier() const { return MoveSpeedMultiplier; }

	/** Status.* tags of the active effects. */
	void GetActiveEffectTags(FGameplayTagContainer& OutTags) const;

	/** Broadcast when an effect starts or ends. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Status")
	FTDOnStatusEffectsChanged OnEffectsChanged;

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	struct FActiveEffect
	{
		FTDStatusEffectSpec Spec;
		double EndTime = 0.0;
		TWeakObjectPtr<AActor> Causer;
	};

	/** Deals damage over time and removes expired effects. */
	void UpdateEffects();

	void RecalculateMoveSpeedMultiplier();

protected:
	/** How often damage over time is dealt and expiry checked, seconds. Not balance: damage is per second. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Status", meta = (ClampMin = "0.05"))
	float UpdateInterval = 0.5f;

private:
	TMap<FGameplayTag, FActiveEffect> ActiveEffects;

	float MoveSpeedMultiplier = 1.0f;

	FTimerHandle UpdateTimerHandle;
};
