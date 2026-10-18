#include "Towers/TDProjectile.h"

#include "Combat/TDHealthComponent.h"
#include "Combat/TDStatusEffectComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Systems/TDSpawnSubsystem.h"

namespace TDProjectile
{
	/** Diameter of the impact effect mesh at scale 1, cm (see ImpactEffectClass). */
	constexpr float ImpactEffectMeshDiameter = 100.0f;
}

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

	UpdateFlight(DeltaSeconds);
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
	else if (IsValid(DirectTarget) && !DirectTarget->GetHealthComponent()->IsDead())
	{
		HitEnemy(DirectTarget);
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

	if (ImpactEffectClass)
	{
		const float Scale = Params.SplashRadius * 2.0f / TDProjectile::ImpactEffectMeshDiameter;
		SpawnSubsystem->SpawnEffect(ImpactEffectClass, FTransform(FRotator::ZeroRotator, ImpactLocation, FVector(Scale)));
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
