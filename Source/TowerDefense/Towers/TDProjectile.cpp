#include "Towers/TDProjectile.h"

#include "Combat/TDHealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemies/TDEnemyBase.h"

ATDProjectile::ATDProjectile()
{
	// Flight needs every frame (DECISIONS #53).
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Mesh->SetGenerateOverlapEvents(false);
}

void ATDProjectile::Initialize(ATDEnemyBase* InTarget, const FTDDamageInfo& InDamageInfo, float InSpeed)
{
	ensureMsgf(!HasActorBegunPlay(), TEXT("Initialize must be called before BeginPlay"));

	Target = InTarget;
	DamageInfo = InDamageInfo;
	Speed = InSpeed;
	TargetLocation = IsValid(InTarget) ? InTarget->GetAimLocation() : GetActorLocation();
}

void ATDProjectile::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const ATDEnemyBase* CurrentTarget = Target.Get();
	const bool bTargetAlive = IsValid(CurrentTarget) && !CurrentTarget->GetHealthComponent()->IsDead();
	if (bTargetAlive)
	{
		TargetLocation = CurrentTarget->GetAimLocation();
	}

	const FVector ToTarget = TargetLocation - GetActorLocation();
	const float Step = Speed * DeltaSeconds;
	if (ToTarget.SizeSquared() <= FMath::Square(Step))
	{
		if (bTargetAlive)
		{
			CurrentTarget->GetHealthComponent()->ApplyDamage(DamageInfo);
		}
		Finish();
		return;
	}

	const FVector Direction = ToTarget.GetSafeNormal();
	SetActorLocationAndRotation(GetActorLocation() + Direction * Step, Direction.Rotation());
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
