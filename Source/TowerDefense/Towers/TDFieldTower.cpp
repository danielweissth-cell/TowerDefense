#include "Towers/TDFieldTower.h"

#include "Components/StaticMeshComponent.h"
#include "Enemies/TDEnemyBase.h"
#include "Systems/TDSpawnSubsystem.h"

ATDFieldTower::ATDFieldTower()
{
	FieldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FieldMesh"));
	FieldMesh->SetupAttachment(Root);
	FieldMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FieldMesh->SetCastShadow(false);
}

void ATDFieldTower::BeginPlay()
{
	Super::BeginPlay();

	UpdateFieldSize();
}

void ATDFieldTower::Fire(ATDEnemyBase* Target)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}

	// The target only tells that someone is in range: the pulse catches everyone there.
	const FVector Center = GetActorLocation();
	const float RangeSquared = FMath::Square(GetAttackRange());
	const FTDDamageInfo DamageInfo = MakeDamageInfo();
	LastHitCount = 0;
	const TArray<TObjectPtr<ATDEnemyBase>> Enemies = SpawnSubsystem->GetActiveEnemies();
	for (ATDEnemyBase* Enemy : Enemies)
	{
		if (CanAttack(Enemy) && FVector::DistSquared2D(Center, Enemy->GetActorLocation()) <= RangeSquared)
		{
			HitEnemy(Enemy, DamageInfo);
			++LastHitCount;
		}
	}

	// The range may grow on upgrade or from a support tower.
	UpdateFieldSize();
	StartFireCooldown();
}

void ATDFieldTower::UpdateFieldSize()
{
	const float Scale = GetAttackRange() / FieldMeshRadius;
	FieldMesh->SetRelativeScale3D(FVector(Scale, Scale, FieldMesh->GetRelativeScale3D().Z));
}
