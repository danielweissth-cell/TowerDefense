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

float UTDHealthComponent::ApplyDamage(const FTDDamageInfo& DamageInfo)
{
	if (bIsDead || DamageInfo.Amount <= 0.0f)
	{
		return 0.0f;
	}

	const float AppliedDamage = FMath::Min(DamageInfo.Amount, Health);
	Health -= AppliedDamage;
	OnHealthChanged.Broadcast(this, Health, MaxHealth);

	if (Health <= 0.0f)
	{
		bIsDead = true;
		OnDied.Broadcast(this, DamageInfo);
	}
	return AppliedDamage;
}
