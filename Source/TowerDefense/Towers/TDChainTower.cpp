#include "Towers/TDChainTower.h"

#include "Components/StaticMeshComponent.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"

void ATDChainTower::Fire(ATDEnemyBase* Target)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	const FTDTowerStatsRow* Stats = GetTowerData()->FindStats(GetLevelIndex());
	if (!SpawnSubsystem || !Stats)
	{
		return;
	}

	// The chain is picked first and damaged after: a kill must not change who is next.
	TArray<ATDEnemyBase*> Chain = {Target};
	const float ChainRangeSquared = FMath::Square(Stats->ChainRange);
	for (int32 Jump = 0; Jump < Stats->ChainJumps; ++Jump)
	{
		const FVector From = Chain.Last()->GetActorLocation();
		ATDEnemyBase* Next = nullptr;
		double NextDistanceSquared = ChainRangeSquared;
		for (ATDEnemyBase* Enemy : SpawnSubsystem->GetActiveEnemies())
		{
			const double DistanceSquared = FVector::DistSquared2D(From, Enemy->GetActorLocation());
			if (DistanceSquared <= NextDistanceSquared && CanAttack(Enemy) && !Chain.Contains(Enemy))
			{
				Next = Enemy;
				NextDistanceSquared = DistanceSquared;
			}
		}
		if (!Next)
		{
			break;
		}
		Chain.Add(Next);
	}

	TArray<FVector> Points = {Muzzle->GetComponentLocation()};
	FTDDamageInfo DamageInfo = MakeDamageInfo();
	for (ATDEnemyBase* Enemy : Chain)
	{
		Points.Add(Enemy->GetActorLocation());
		SpawnSubsystem->SpawnParticleEffect(HitEffect, Enemy->GetActorLocation());
		HitEnemy(Enemy, DamageInfo);
		DamageInfo.Amount *= Stats->ChainFalloff;
	}
	LastHitCount = Chain.Num();
	ShowArcs(Points);

	if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
	{
		AudioSubsystem->PlaySound(FireSound);
	}
	StartFireCooldown();
}

void ATDChainTower::ShowArcs(const TArray<FVector>& Points)
{
	if (!IsValid(ArcMesh))
	{
		return;
	}

	for (int32 Index = 0; Index + 1 < Points.Num(); ++Index)
	{
		if (!ArcComponents.IsValidIndex(Index))
		{
			UStaticMeshComponent* Arc = NewObject<UStaticMeshComponent>(this);
			Arc->SetStaticMesh(ArcMesh);
			Arc->SetMaterial(0, ArcMaterial);
			Arc->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Arc->SetCastShadow(false);
			Arc->SetupAttachment(GetRootComponent());
			Arc->SetUsingAbsoluteLocation(true);
			Arc->SetUsingAbsoluteRotation(true);
			Arc->SetUsingAbsoluteScale(true);
			Arc->RegisterComponent();
			ArcComponents.Add(Arc);
		}

		const FVector ToNext = Points[Index + 1] - Points[Index];
		UStaticMeshComponent* Arc = ArcComponents[Index];
		Arc->SetWorldLocationAndRotation(Points[Index] + ToNext * 0.5f, ToNext.Rotation());
		Arc->SetWorldScale3D(FVector(ToNext.Size() / ArcMeshLength, ArcThickness, ArcThickness));
		Arc->SetVisibility(true);
	}
	for (int32 Index = Points.Num() - 1; Index < ArcComponents.Num(); ++Index)
	{
		ArcComponents[Index]->SetVisibility(false);
	}
	GetWorldTimerManager().SetTimer(ArcTimerHandle, this, &ThisClass::HideArcs, ArcDuration);
}

void ATDChainTower::HideArcs()
{
	for (UStaticMeshComponent* Arc : ArcComponents)
	{
		Arc->SetVisibility(false);
	}
}
