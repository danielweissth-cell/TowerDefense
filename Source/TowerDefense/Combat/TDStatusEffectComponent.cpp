#include "Combat/TDStatusEffectComponent.h"

#include "Combat/TDDamageInfo.h"
#include "Combat/TDHealthComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

UTDStatusEffectComponent::UTDStatusEffectComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTDStatusEffectComponent::ApplyEffect(const FTDStatusEffectSpec& Spec, AActor* Causer)
{
	if (!Spec.EffectTag.IsValid() || Spec.Duration <= 0.0f)
	{
		return;
	}

	const double EndTime = GetWorld()->GetTimeSeconds() + Spec.Duration;
	FActiveEffect* Existing = ActiveEffects.Find(Spec.EffectTag);
	const bool bIsNew = Existing == nullptr;
	if (bIsNew)
	{
		ActiveEffects.Add(Spec.EffectTag, FActiveEffect{Spec, EndTime, Causer});
	}
	else
	{
		Existing->Spec.MoveSpeedMultiplier = FMath::Min(Existing->Spec.MoveSpeedMultiplier, Spec.MoveSpeedMultiplier);
		Existing->Spec.DamagePerSecond = FMath::Max(Existing->Spec.DamagePerSecond, Spec.DamagePerSecond);
		Existing->EndTime = FMath::Max(Existing->EndTime, EndTime);
		Existing->Causer = Causer;
	}

	RecalculateMoveSpeedMultiplier();
	if (!GetWorld()->GetTimerManager().IsTimerActive(UpdateTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(UpdateTimerHandle, this, &ThisClass::UpdateEffects, UpdateInterval, true);
	}
	if (bIsNew)
	{
		OnEffectsChanged.Broadcast();
	}
}

void UTDStatusEffectComponent::ClearEffects()
{
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(UpdateTimerHandle);
	}
	if (ActiveEffects.IsEmpty())
	{
		return;
	}

	ActiveEffects.Reset();
	RecalculateMoveSpeedMultiplier();
	OnEffectsChanged.Broadcast();
}

void UTDStatusEffectComponent::GetActiveEffectTags(FGameplayTagContainer& OutTags) const
{
	for (const TPair<FGameplayTag, FActiveEffect>& Pair : ActiveEffects)
	{
		OutTags.AddTag(Pair.Key);
	}
}

void UTDStatusEffectComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(UpdateTimerHandle);
	}
	Super::EndPlay(EndPlayReason);
}

void UTDStatusEffectComponent::UpdateEffects()
{
	UTDHealthComponent* Health = GetOwner() ? GetOwner()->FindComponentByClass<UTDHealthComponent>() : nullptr;

	// Collect first: damage can kill the owner and end its play while we iterate.
	TArray<FTDDamageInfo> Hits;
	for (const TPair<FGameplayTag, FActiveEffect>& Pair : ActiveEffects)
	{
		const FTDStatusEffectSpec& Spec = Pair.Value.Spec;
		if (Spec.DamagePerSecond > 0.0f)
		{
			FTDDamageInfo& Hit = Hits.AddDefaulted_GetRef();
			Hit.Amount = Spec.DamagePerSecond * UpdateInterval;
			Hit.DamageType = Spec.DamageType;
			Hit.DamageCauser = Pair.Value.Causer;
		}
	}

	const double Now = GetWorld()->GetTimeSeconds();
	const int32 CountBefore = ActiveEffects.Num();
	for (auto It = ActiveEffects.CreateIterator(); It; ++It)
	{
		if (It->Value.EndTime <= Now)
		{
			It.RemoveCurrent();
		}
	}
	const bool bAnyRemoved = ActiveEffects.Num() != CountBefore;
	if (ActiveEffects.IsEmpty())
	{
		GetWorld()->GetTimerManager().ClearTimer(UpdateTimerHandle);
	}
	if (bAnyRemoved)
	{
		RecalculateMoveSpeedMultiplier();
		OnEffectsChanged.Broadcast();
	}

	for (const FTDDamageInfo& Hit : Hits)
	{
		if (!IsValid(Health) || Health->IsDead())
		{
			break;
		}
		Health->ApplyDamage(Hit);
	}
}

void UTDStatusEffectComponent::RecalculateMoveSpeedMultiplier()
{
	MoveSpeedMultiplier = 1.0f;
	for (const TPair<FGameplayTag, FActiveEffect>& Pair : ActiveEffects)
	{
		MoveSpeedMultiplier *= Pair.Value.Spec.MoveSpeedMultiplier;
	}
}
