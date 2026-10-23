#include "Towers/TDRailgunTower.h"

#include "Components/StaticMeshComponent.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"

ATDRailgunTower::ATDRailgunTower()
{
	TrailRoot = CreateDefaultSubobject<USceneComponent>(TEXT("TrailRoot"));
	TrailRoot->SetupAttachment(Muzzle);

	TrailMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TrailMesh"));
	TrailMesh->SetupAttachment(TrailRoot);
	TrailMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TrailMesh->SetCastShadow(false);
}

void ATDRailgunTower::BeginPlay()
{
	Super::BeginPlay();

	HideTrail();
}

void ATDRailgunTower::Fire(ATDEnemyBase* Target)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	const FTDTowerStatsRow* Stats = GetTowerData()->FindStats(GetLevelIndex());
	if (!SpawnSubsystem || !Stats)
	{
		return;
	}

	const FVector Impact = Target->GetActorLocation();
	const float RadiusSquared = FMath::Square(Stats->SplashRadius);
	const FTDDamageInfo DamageInfo = MakeDamageInfo();

	// Copy: killed enemies are removed from the list.
	LastHitCount = 0;
	const TArray<TObjectPtr<ATDEnemyBase>> Enemies = SpawnSubsystem->GetActiveEnemies();
	for (ATDEnemyBase* Enemy : Enemies)
	{
		// The target itself always counts, even with no radius.
		if (CanAttack(Enemy)
			&& (Enemy == Target || FVector::DistSquared2D(Enemy->GetActorLocation(), Impact) <= RadiusSquared))
		{
			HitEnemy(Enemy, DamageInfo);
			SpawnSubsystem->SpawnParticleEffect(HitEffect, Enemy->GetActorLocation());
			++LastHitCount;
		}
	}

	const FVector TrailStart = TrailRoot->GetComponentLocation();
	const FVector TrailEnd = Impact;
	TrailRoot->SetWorldRotation((TrailEnd - TrailStart).Rotation());
	const FVector Scale = TrailRoot->GetComponentScale();
	TrailRoot->SetWorldScale3D(FVector(FVector::Dist(TrailStart, TrailEnd) / TrailMeshLength, Scale.Y, Scale.Z));
	TrailRoot->SetVisibility(true, true);
	GetWorldTimerManager().SetTimer(TrailTimerHandle, this, &ThisClass::HideTrail, TrailDuration);

	if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
	{
		AudioSubsystem->PlaySound(FireSound);
	}
	StartFireCooldown();
}

void ATDRailgunTower::HideTrail()
{
	TrailRoot->SetVisibility(false, true);
}
