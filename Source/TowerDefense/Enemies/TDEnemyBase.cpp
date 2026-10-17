#include "Enemies/TDEnemyBase.h"

#include "Combat/TDHealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/TDEnemyData.h"
#include "Data/TDEnemyStatsRow.h"
#include "Level/TDPath.h"
#include "TowerDefense.h"

ATDEnemyBase::ATDEnemyBase()
{
	// Movement needs every frame (DECISIONS #46).
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Mesh->SetGenerateOverlapEvents(false);

	HealthComponent = CreateDefaultSubobject<UTDHealthComponent>(TEXT("HealthComponent"));
}

void ATDEnemyBase::Initialize(UTDEnemyData* InEnemyData, ATDPath* InPath)
{
	ensureMsgf(!HasActorBegunPlay(), TEXT("Initialize must be called before BeginPlay"));

	EnemyData = InEnemyData;
	Path = InPath;
}

void ATDEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(EnemyData) || !IsValid(Path))
	{
		UE_LOG(LogTD, Error, TEXT("%s has no enemy data or path; was it spawned outside UTDSpawnSubsystem?"),
			*GetName());
		return;
	}

	const FTDEnemyStatsRow* Stats = EnemyData->FindStats();
	if (!Stats)
	{
		UE_LOG(LogTD, Error, TEXT("%s: stats row is not set in %s"), *GetName(), *EnemyData->GetName());
		return;
	}

	MoveSpeed = Stats->MoveSpeed;
	HealthComponent->OnDied.AddDynamic(this, &ThisClass::HandleDied);
	HealthComponent->SetDamageResistances(Stats->DamageResistances);
	HealthComponent->InitializeHealth(Stats->MaxHealth);

	DistanceAlongPath = 0.0f;
	UpdateLocationOnPath();
	SetActorTickEnabled(true);
}

void ATDEnemyBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float PathLength = Path->GetPathLength();
	DistanceAlongPath = FMath::Min(DistanceAlongPath + MoveSpeed * DeltaSeconds, PathLength);
	UpdateLocationOnPath();

	if (DistanceAlongPath >= PathLength && !bHasReachedPathEnd)
	{
		bHasReachedPathEnd = true;
		SetActorTickEnabled(false);
		OnReachedPathEnd.Broadcast(this);
	}
}

FVector ATDEnemyBase::GetAimLocation() const
{
	return Mesh->Bounds.Origin;
}

FVector ATDEnemyBase::PredictLocation(float Seconds) const
{
	if (!IsValid(Path))
	{
		return GetActorLocation();
	}

	const float Distance = FMath::Min(DistanceAlongPath + MoveSpeed * Seconds, Path->GetPathLength());
	return Path->GetLocationAtDistance(Distance);
}

float ATDEnemyBase::GetRemainingPathDistance() const
{
	return IsValid(Path) ? Path->GetPathLength() - DistanceAlongPath : 0.0f;
}

void ATDEnemyBase::GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const
{
	if (IsValid(EnemyData))
	{
		TagContainer.AppendTags(EnemyData->EnemyTags);
	}
}

void ATDEnemyBase::UpdateLocationOnPath()
{
	// Only yaw: enemies stay upright on slopes.
	const FRotator PathRotation = Path->GetRotationAtDistance(DistanceAlongPath);
	SetActorLocationAndRotation(Path->GetLocationAtDistance(DistanceAlongPath), FRotator(0.0f, PathRotation.Yaw, 0.0f));
}

void ATDEnemyBase::HandleDied(UTDHealthComponent* DeadHealthComponent, const FTDDamageInfo& KillingBlow)
{
	SetActorTickEnabled(false);
	OnKilled.Broadcast(this, KillingBlow);
}
