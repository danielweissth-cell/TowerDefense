#include "Combat/TDHealthComponent.h"

UTDHealthComponent::UTDHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTDHealthComponent::InitializeHealth(float InMaxHealth)
{
	ensureMsgf(InMaxHealth > 0.0f, TEXT("%s: max health must be positive"), *GetNameSafe(GetOwner()));

	MaxHealth = FMath::Max(InMaxHealth, 0.0f);
	Health = MaxHealth;
	bIsDead = false;
	OnHealthChanged.Broadcast(this, Health, MaxHealth);
}

void UTDHealthComponent::SetDamageResistances(const TMap<FGameplayTag, float>& InDamageResistances)
{
	DamageResistances = InDamageResistances;
}

float UTDHealthComponent::GetDamageResistance(FGameplayTag DamageType) const
{
	return FMath::Clamp(DamageResistances.FindRef(DamageType), 0.0f, 1.0f);
}

float UTDHealthComponent::ApplyDamage(const FTDDamageInfo& DamageInfo)
{
	const float Damage = DamageInfo.Amount * (1.0f - GetDamageResistance(DamageInfo.DamageType));
	if (bIsDead || Damage <= 0.0f)
	{
		return 0.0f;
	}

	const float AppliedDamage = FMath::Min(Damage, Health);
	Health -= AppliedDamage;
	OnHealthChanged.Broadcast(this, Health, MaxHealth);

	if (Health <= 0.0f)
	{
		bIsDead = true;
		OnDied.Broadcast(this, DamageInfo);
	}
	return AppliedDamage;
}
