#include "Towers/TDTowerBase.h"

#include "Combat/TDHealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"
#include "TowerDefense.h"

ATDTowerBase::ATDTowerBase()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(Root);

	TurretPivot = CreateDefaultSubobject<USceneComponent>(TEXT("TurretPivot"));
	TurretPivot->SetupAttachment(Root);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(TurretPivot);
}

void ATDTowerBase::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(TowerData))
	{
		UE_LOG(LogTD, Error, TEXT("%s: TowerData is not set"), *GetName());
		return;
	}

	const FTDTowerStatsRow* Stats = TowerData->FindStats();
	if (!Stats)
	{
		UE_LOG(LogTD, Error, TEXT("%s: stats row is not set in %s"), *GetName(), *TowerData->GetName());
		return;
	}

	Range = Stats->Range;
	TurnSpeed = Stats->TurnSpeed;

	// Random first delay spreads the searches of many towers over different frames.
	GetWorldTimerManager().SetTimer(TargetSearchTimerHandle, this, &ThisClass::UpdateTarget, TargetSearchInterval, true,
		FMath::FRandRange(0.0f, TargetSearchInterval));
}

void ATDTowerBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const ATDEnemyBase* Target = CurrentTarget.Get();
	if (!CanAttack(Target))
	{
		SetCurrentTarget(nullptr);
		return;
	}

	const FVector ToTarget = Target->GetActorLocation() - TurretPivot->GetComponentLocation();
	const FRotator DesiredRotation(0.0f, ToTarget.Rotation().Yaw, 0.0f);
	const FRotator NewRotation =
		FMath::RInterpConstantTo(TurretPivot->GetComponentRotation(), DesiredRotation, DeltaSeconds, TurnSpeed);
	TurretPivot->SetWorldRotation(NewRotation);
}

void ATDTowerBase::UpdateTarget()
{
	SetCurrentTarget(FindBestTarget());
}

ATDEnemyBase* ATDTowerBase::FindBestTarget() const
{
	const UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return nullptr;
	}

	const FVector TowerLocation = GetActorLocation();
	const float RangeSquared = FMath::Square(Range);

	ATDEnemyBase* BestTarget = nullptr;
	float BestRemainingDistance = TNumericLimits<float>::Max();
	for (ATDEnemyBase* Enemy : SpawnSubsystem->GetActiveEnemies())
	{
		if (!CanAttack(Enemy) || FVector::DistSquared2D(TowerLocation, Enemy->GetActorLocation()) > RangeSquared)
		{
			continue;
		}

		const float RemainingDistance = Enemy->GetRemainingPathDistance();
		if (RemainingDistance < BestRemainingDistance)
		{
			BestRemainingDistance = RemainingDistance;
			BestTarget = Enemy;
		}
	}
	return BestTarget;
}

bool ATDTowerBase::CanAttack(const ATDEnemyBase* Enemy) const
{
	return IsValid(Enemy) && !Enemy->GetHealthComponent()->IsDead()
		&& Enemy->HasAnyMatchingGameplayTags(TowerData->TargetableEnemyTags);
}

void ATDTowerBase::SetCurrentTarget(ATDEnemyBase* NewTarget)
{
	CurrentTarget = NewTarget;
	SetActorTickEnabled(NewTarget != nullptr);
}
