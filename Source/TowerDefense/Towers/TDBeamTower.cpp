#include "Towers/TDBeamTower.h"

#include "Combat/TDHealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"

ATDBeamTower::ATDBeamTower()
{
	BeamRoot = CreateDefaultSubobject<USceneComponent>(TEXT("BeamRoot"));
	BeamRoot->SetupAttachment(Muzzle);

	BeamMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BeamMesh"));
	BeamMesh->SetupAttachment(BeamRoot);
	BeamMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BeamMesh->SetCastShadow(false);
}

void ATDBeamTower::BeginPlay()
{
	Super::BeginPlay();

	// Children come from the Blueprint, so they are hidden here rather than in the constructor.
	BeamRoot->SetVisibility(false, true);
}

void ATDBeamTower::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const ATDEnemyBase* Target = GetCurrentTarget();
	if (!bIsBeamOn || !IsValid(Target) || Target->GetHealthComponent()->IsDead())
	{
		SetBeamVisible(false);
		return;
	}

	// Stretched from the muzzle to the target every frame: both move.
	const FVector Start = BeamRoot->GetComponentLocation();
	const FVector ToTarget = Target->GetActorLocation() - Start;
	BeamRoot->SetWorldRotation(ToTarget.Rotation());
	const FVector Scale = BeamRoot->GetComponentScale();
	BeamRoot->SetWorldScale3D(FVector(ToTarget.Size() / BeamMeshLength, Scale.Y, Scale.Z));
}

void ATDBeamTower::Fire(ATDEnemyBase* Target)
{
	const FTDTowerStatsRow* Stats = GetTowerData()->FindStats(GetLevelIndex());
	const bool bSameTarget = RampTarget.Get() == Target;
	BeamMultiplier = bSameTarget && Stats ? FMath::Min(BeamMultiplier + Stats->BeamRampPerHit, Stats->BeamMaxMultiplier)
										  : 1.0f;
	RampTarget = Target;

	FTDDamageInfo DamageInfo = MakeDamageInfo();
	DamageInfo.Amount *= BeamMultiplier;
	HitEnemy(Target, DamageInfo);

	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->SpawnParticleEffect(HitEffect, Target->GetActorLocation());
	}
	// The sound marks a new lock-on, not every tick of the beam.
	if (!bSameTarget)
	{
		if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
		{
			AudioSubsystem->PlaySound(FireSound);
		}
	}
	SetBeamVisible(true);
	StartFireCooldown();
}

void ATDBeamTower::HandleTargetChanged(ATDEnemyBase* NewTarget)
{
	RampTarget.Reset();
	BeamMultiplier = 1.0f;
	SetBeamVisible(false);
}

void ATDBeamTower::SetBeamVisible(bool bVisible)
{
	if (bIsBeamOn != bVisible)
	{
		bIsBeamOn = bVisible;
		BeamRoot->SetVisibility(bVisible, true);
	}
}
