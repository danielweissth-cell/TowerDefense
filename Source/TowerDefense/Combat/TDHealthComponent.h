#pragma once

#include "CoreMinimal.h"
#include "Combat/TDDamageInfo.h"
#include "Components/ActorComponent.h"
#include "TDHealthComponent.generated.h"

class UTDHealthComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FTDOnHealthChanged, UTDHealthComponent*, HealthComponent, float, Health,
	float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FTDOnShieldChanged, UTDHealthComponent*, HealthComponent, float, Shield,
	float, MaxShield);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTDOnDied, UTDHealthComponent*, HealthComponent, const FTDDamageInfo&,
	KillingBlow);

/**
 * Health of anything that can be damaged, with an optional shield that takes damage first and recovers after a pause
 * without damage. The owner sets both from its data. The shield recovers on a timer only while it is not full.
 */
UCLASS(ClassGroup = "TD", meta = (BlueprintSpawnableComponent))
class TOWERDEFENSE_API UTDHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTDHealthComponent();

	/** Sets max health and fills health to it. */
	void InitializeHealth(float InMaxHealth);

	/**
	 * Sets the shield and fills it. MaxShield 0 = no shield. It recovers by RegenPerSecond after RegenDelay without
	 * damage and, with RestoreInterval above 0, is also filled up again every RestoreInterval seconds.
	 */
	void InitializeShield(float InMaxShield, float InRegenDelay, float InRegenPerSecond, float InRestoreInterval = 0.0f);

	/** Fraction of damage blocked per Damage.* type (0..1). The owner sets it from its data. */
	void SetDamageResistances(const TMap<FGameplayTag, float>& InDamageResistances);

	/** Fraction of damage of this type the owner ignores, 0 if it has no resistance. */
	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetDamageResistance(FGameplayTag DamageType) const;

	/**
	 * Applies a hit reduced by the resistance to its type; the shield takes it first.
	 * Returns the health actually removed (0 if already dead or the shield took it all).
	 */
	float ApplyDamage(const FTDDamageInfo& DamageInfo);

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetHealth() const { return Health; }

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	bool IsDead() const { return bIsDead; }

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetShield() const { return Shield; }

	UFUNCTION(BlueprintPure, Category = "TD|Health")
	float GetMaxShield() const { return MaxShield; }

	UPROPERTY(BlueprintAssignable, Category = "TD|Health")
	FTDOnShieldChanged OnShieldChanged;

	UPROPERTY(BlueprintAssignable, Category = "TD|Health")
	FTDOnHealthChanged OnHealthChanged;

	/** Broadcast once, when health reaches zero. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Health")
	FTDOnDied OnDied;

protected:
	/** How often the recovering shield updates, seconds. Smoothness only, not balance. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Health", meta = (ClampMin = "0.02"))
	float ShieldRegenTickInterval = 0.1f;

private:
	/** Restarts the pause before the shield recovers. */
	void RestartShieldRegen();

	void RegenerateShield();

	void RestoreShield();

	TMap<FGameplayTag, float> DamageResistances;

	FTimerHandle ShieldRegenTimerHandle;

	FTimerHandle ShieldRestoreTimerHandle;

	float Shield = 0.0f;
	float MaxShield = 0.0f;
	float ShieldRegenDelay = 0.0f;
	float ShieldRegenPerSecond = 0.0f;

	float Health = 0.0f;
	float MaxHealth = 0.0f;
	bool bIsDead = false;
};
