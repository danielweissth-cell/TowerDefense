#include "Combat/TDHealthComponent.h"

#include "Engine/World.h"
#include "TimerManager.h"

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

void UTDHealthComponent::InitializeShield(float InMaxShield, float InRegenDelay, float InRegenPerSecond,
	float InRestoreInterval)
{
	MaxShield = FMath::Max(InMaxShield, 0.0f);
	Shield = MaxShield;
	if (MaxShield > 0.0f && InRestoreInterval > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(
			ShieldRestoreTimerHandle, this, &ThisClass::RestoreShield, InRestoreInterval, true);
	}
	ShieldRegenDelay = FMath::Max(InRegenDelay, 0.0f);
	ShieldRegenPerSecond = FMath::Max(InRegenPerSecond, 0.0f);
	OnShieldChanged.Broadcast(this, Shield, MaxShield);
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
	float Damage = DamageInfo.Amount * (1.0f - GetDamageResistance(DamageInfo.DamageType));
	if (bIsDead || Damage <= 0.0f)
	{
		return 0.0f;
	}

	if (MaxShield > 0.0f)
	{
		const float Absorbed = FMath::Min(Damage, Shield);
		if (Absorbed > 0.0f)
		{
			Shield -= Absorbed;
			Damage -= Absorbed;
			OnShieldChanged.Broadcast(this, Shield, MaxShield);
		}
		RestartShieldRegen();
		if (Damage <= 0.0f)
		{
			return 0.0f;
		}
	}

	const float AppliedDamage = FMath::Min(Damage, Health);
	Health -= AppliedDamage;
	OnHealthChanged.Broadcast(this, Health, MaxHealth);

	if (Health <= 0.0f)
	{
		bIsDead = true;
		GetWorld()->GetTimerManager().ClearTimer(ShieldRegenTimerHandle);
		GetWorld()->GetTimerManager().ClearTimer(ShieldRestoreTimerHandle);
		OnDied.Broadcast(this, DamageInfo);
	}
	return AppliedDamage;
}

void UTDHealthComponent::RestartShieldRegen()
{
	if (ShieldRegenPerSecond > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(ShieldRegenTimerHandle, this, &ThisClass::RegenerateShield,
			ShieldRegenTickInterval, true, ShieldRegenDelay);
	}
}

void UTDHealthComponent::RestoreShield()
{
	Shield = MaxShield;
	OnShieldChanged.Broadcast(this, Shield, MaxShield);
}

void UTDHealthComponent::RegenerateShield()
{
	Shield = FMath::Min(Shield + ShieldRegenPerSecond * ShieldRegenTickInterval, MaxShield);
	OnShieldChanged.Broadcast(this, Shield, MaxShield);
	if (Shield >= MaxShield)
	{
		GetWorld()->GetTimerManager().ClearTimer(ShieldRegenTimerHandle);
	}
}
