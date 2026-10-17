#pragma once

#include "CoreMinimal.h"
#include "Combat/TDDamageInfo.h"
#include "Components/ActorComponent.h"
#include "TDHealthComponent.generated.h"

class UTDHealthComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FTDOnHealthChanged, UTDHealthComponent*, HealthComponent, float, Health,
	float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTDOnDied, UTDHealthComponent*, HealthComponent, const FTDDamageInfo&,
	KillingBlow);

/** Health of anything that can be damaged. The owner sets max health from its data. */
UCLASS(ClassGroup = "TD", meta = (BlueprintSpawnableComponent))
class TOWERDEFENSE_API UTDHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTDHealthComponent();

	/** Sets max health and fills health to it. */
	void InitializeHealth(float InMaxHealth);

	/** Applies a hit. Returns the health actually removed (0 if already dead). */
	float ApplyDamage(const FTDDamageInfo& DamageInfo);

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetHealth() const { return Health; }

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	bool IsDead() const { return bIsDead; }

	UPROPERTY(BlueprintAssignable, Category = "TD|Health")
	FTDOnHealthChanged OnHealthChanged;

	/** Broadcast once, when health reaches zero. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Health")
	FTDOnDied OnDied;

private:
	float Health = 0.0f;
	float MaxHealth = 0.0f;
	bool bIsDead = false;
};
