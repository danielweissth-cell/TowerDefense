#include "Towers/TDProjectile.h"

#include "Combat/TDHealthComponent.h"
#include "Combat/TDStatusEffectComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"

ATDProjectile::ATDProjectile()
{
	// Flight needs every frame (DECISIONS #53).
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Mesh->SetGenerateOverlapEvents(false);
}

void ATDProjectile::Initialize(ATDEnemyBase* InTarget, const FTDDamageInfo& InDamageInfo,
	const FTDProjectileParams& InParams)
{
	ensureMsgf(!HasActorBegunPlay(), TEXT("Initialize must be called before BeginPlay"));

	Target = InTarget;
	DamageInfo = InDamageInfo;
	Params = InParams;
	TargetLocation = IsValid(InTarget) ? InTarget->GetAimLocation() : GetActorLocation();
}

void ATDProjectile::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (MissDistanceLeft > 0.0f)
	{
		UpdateMissFlight(DeltaSeconds);
		return;
	}
	UpdateFlight(DeltaSeconds);
}

void ATDProjectile::UpdateMissFlight(float DeltaSeconds)
{
	const float Step = FMath::Min(Params.Speed * DeltaSeconds, MissDistanceLeft);
	MissDistanceLeft -= Step;
	SetActorLocation(GetActorLocation() + GetActorForwardVector() * Step);
	if (MissDistanceLeft <= 0.0f)
	{
		Finish();
	}
}

void ATDProjectile::UpdateFlight(float DeltaSeconds)
{
	ATDEnemyBase* CurrentTarget = Target.Get();
	const bool bTargetAlive = IsValid(CurrentTarget) && !CurrentTarget->GetHealthComponent()->IsDead();
	if (bTargetAlive)
	{
		TargetLocation = CurrentTarget->GetAimLocation();
	}

	const FVector ToTarget = TargetLocation - GetActorLocation();
	const float Step = Params.Speed * DeltaSeconds;
	if (ToTarget.SizeSquared() <= FMath::Square(Step))
	{
		Impact(TargetLocation, bTargetAlive ? CurrentTarget : nullptr);
		return;
	}

	const FVector Direction = ToTarget.GetSafeNormal();
	SetActorLocationAndRotation(GetActorLocation() + Direction * Step, Direction.Rotation());
}

void ATDProjectile::Impact(const FVector& ImpactLocation, ATDEnemyBase* DirectTarget)
{
	if (Params.SplashRadius > 0.0f)
	{
		ApplySplashDamage(ImpactLocation);
	}
	else
	{
		const bool bTargetAlive = IsValid(DirectTarget) && !DirectTarget->GetHealthComponent()->IsDead();
		if (bTargetAlive && DirectTarget->TryEvade())
		{
			MissDistanceLeft = FMath::Max(MissFlightDistance, KINDA_SMALL_NUMBER);
			return;
		}

		if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
		{
			SpawnSubsystem->SpawnParticleEffect(HitEffect, ImpactLocation);
		}
		if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
		{
			AudioSubsystem->PlaySound(HitSound);
		}

		if (bTargetAlive)
		{
			HitEnemy(DirectTarget);
		}
	}
	Finish();
}

void ATDProjectile::HitEnemy(ATDEnemyBase* Enemy) const
{
	Enemy->GetHealthComponent()->ApplyDamage(DamageInfo);
	if (Enemy->GetHealthComponent()->IsDead())
	{
		return;
	}

	for (const FTDStatusEffectSpec& Effect : Params.OnHitEffects)
	{
		Enemy->GetStatusEffectComponent()->ApplyEffect(Effect, DamageInfo.DamageCauser.Get());
	}
}

void ATDProjectile::ApplySplashDamage(const FVector& ImpactLocation) const
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}

	SpawnSubsystem->SpawnParticleEffect(SplashEffect, ImpactLocation, Params.SplashRadius / SplashEffectRadius);
	if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
	{
		AudioSubsystem->PlaySound(SplashSound);
	}

	// Copy: killed enemies are removed from the list.
	const float RadiusSquared = FMath::Square(Params.SplashRadius);
	const TArray<TObjectPtr<ATDEnemyBase>> Enemies = SpawnSubsystem->GetActiveEnemies();
	for (ATDEnemyBase* Enemy : Enemies)
	{
		if (IsValid(Enemy) && !Enemy->GetHealthComponent()->IsDead()
			&& Enemy->HasAnyMatchingGameplayTags(Params.AffectedEnemyTags)
			&& FVector::DistSquared2D(Enemy->GetActorLocation(), ImpactLocation) <= RadiusSquared)
		{
			HitEnemy(Enemy);
		}
	}
}

void ATDProjectile::Finish()
{
	if (bIsFinished)
	{
		return;
	}

	bIsFinished = true;
	SetActorTickEnabled(false);
	OnFinished.Broadcast(this);
}
