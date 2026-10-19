#include "Towers/TDTowerBase.h"

#include "Combat/TDDamageInfo.h"
#include "Combat/TDHealthComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"
#include "TowerDefense.h"
#include "Towers/TDProjectile.h"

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

	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(TurretPivot);
}

void ATDTowerBase::Initialize(UTDTowerData* InTowerData, bool bInIsPreview)
{
	ensureMsgf(!HasActorBegunPlay(), TEXT("Initialize must be called before BeginPlay"));

	TowerData = InTowerData;
	bIsPreview = bInIsPreview;
	if (IsValid(TowerData))
	{
		TargetingMode = TowerData->DefaultTargetingMode;
	}
}

void ATDTowerBase::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(TowerData))
	{
		UE_LOG(LogTD, Error, TEXT("%s has no tower data; was it spawned outside UTDSpawnSubsystem?"), *GetName());
		return;
	}

	if (bIsPreview)
	{
		SetActorEnableCollision(false);
	}

	ApplyLevelLook();

	// The preview needs stats too (the build range indicator shows its Range), but it never shoots.
	if (!ApplyLevelStats() || bIsPreview || !CanShoot())
	{
		return;
	}

	// Random first delay spreads the searches of many towers over different frames.
	GetWorldTimerManager().SetTimer(TargetSearchTimerHandle, this, &ThisClass::UpdateTarget, TargetSearchInterval, true,
		FMath::FRandRange(0.0f, TargetSearchInterval));
}

bool ATDTowerBase::HasNextLevel() const
{
	return IsValid(TowerData) && LevelIndex + 1 < TowerData->GetLevelCount();
}

void ATDTowerBase::Upgrade()
{
	if (!ensureMsgf(HasNextLevel(), TEXT("%s: no level to upgrade to"), *GetName()))
	{
		return;
	}

	++LevelIndex;
	ApplyLevelStats();
	ApplyLevelLook();
	OnLevelChanged(LevelIndex);
}

void ATDTowerBase::ApplyLevelLook()
{
	if (!LevelLooks.IsValidIndex(LevelIndex))
	{
		return;
	}

	for (UStaticMeshComponent* Component : BodyComponents)
	{
		if (IsValid(Component))
		{
			Component->DestroyComponent();
		}
	}
	BodyComponents.Reset();
	BaseMesh->SetVisibility(false);

	float Height = 0.0f;
	for (UStaticMesh* Part : LevelLooks[LevelIndex].BodyParts)
	{
		if (!IsValid(Part))
		{
			continue;
		}

		UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this);
		Component->SetStaticMesh(Part);
		Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Component->SetupAttachment(Root);
		Component->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, Height), FRotator::ZeroRotator);
		Component->SetRelativeScale3D(FVector(BodyScale));
		Component->RegisterComponent();
		BodyComponents.Add(Component);

		const FBox Bounds = Part->GetBoundingBox();
		Height += (Bounds.Max.Z - Bounds.Min.Z) * BodyScale;
	}
	TurretPivot->SetRelativeLocation(FVector(0.0f, 0.0f, Height));
}

bool ATDTowerBase::ApplyLevelStats()
{
	const FTDTowerStatsRow* Stats = TowerData->FindStats(LevelIndex);
	if (!Stats)
	{
		UE_LOG(LogTD, Error, TEXT("%s: stats row of level %d is not set in %s"), *GetName(), LevelIndex + 1,
			*TowerData->GetName());
		return false;
	}

	Range = Stats->Range;
	TurnSpeed = Stats->TurnSpeed;
	Damage = Stats->Damage;
	FireInterval = Stats->FireInterval;
	ProjectileSpeed = Stats->ProjectileSpeed;
	SplashRadius = Stats->SplashRadius;
	AuraDamageBonus = Stats->AuraDamageBonus;
	OnHitEffects = Stats->OnHitEffects;
	return true;
}

void ATDTowerBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	ATDEnemyBase* Target = CurrentTarget.Get();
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

	if (GetWorld()->GetTimeSeconds() >= NextFireTime && IsAimedAt(Target))
	{
		Fire(Target);
	}
}

void ATDTowerBase::UpdateTarget()
{
	SetCurrentTarget(FindBestTarget());
}

bool ATDTowerBase::CanShoot() const
{
	return IsValid(TowerData) && !TowerData->TargetableEnemyTags.IsEmpty();
}

float ATDTowerBase::GetReceivedDamageBonus() const
{
	const UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem || bIsPreview)
	{
		return 0.0f;
	}

	float BestBonus = 0.0f;
	for (const ATDTowerBase* Other : SpawnSubsystem->GetActiveTowers())
	{
		if (IsValid(Other) && Other != this && Other->GetAuraDamageBonus() > BestBonus
			&& FVector::DistSquared2D(Other->GetActorLocation(), GetActorLocation()) <= FMath::Square(Other->GetRange()))
		{
			BestBonus = Other->GetAuraDamageBonus();
		}
	}
	return BestBonus;
}

void ATDTowerBase::SetTargetingMode(ETDTargetingMode NewMode)
{
	TargetingMode = NewMode;
	if (!bIsPreview && HasActorBegunPlay())
	{
		UpdateTarget();
	}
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

	// Lower score is better.
	const auto Score = [this, &TowerLocation](const ATDEnemyBase* Enemy)
	{
		switch (TargetingMode)
		{
		case ETDTargetingMode::Last:
			return -Enemy->GetRemainingPathDistance();
		case ETDTargetingMode::Strongest:
			return -Enemy->GetHealthComponent()->GetHealth();
		case ETDTargetingMode::Closest:
			return static_cast<float>(FVector::DistSquared2D(TowerLocation, Enemy->GetActorLocation()));
		case ETDTargetingMode::First:
		default:
			return Enemy->GetRemainingPathDistance();
		}
	};

	ATDEnemyBase* BestTarget = nullptr;
	float BestScore = TNumericLimits<float>::Max();
	for (ATDEnemyBase* Enemy : SpawnSubsystem->GetActiveEnemies())
	{
		if (!CanAttack(Enemy) || FVector::DistSquared2D(TowerLocation, Enemy->GetActorLocation()) > RangeSquared)
		{
			continue;
		}

		const float EnemyScore = Score(Enemy);
		if (EnemyScore < BestScore)
		{
			BestScore = EnemyScore;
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

bool ATDTowerBase::IsAimedAt(const ATDEnemyBase* Target) const
{
	const float TargetYaw = (Target->GetActorLocation() - TurretPivot->GetComponentLocation()).Rotation().Yaw;
	const float YawError = FMath::Abs(FRotator::NormalizeAxis(TargetYaw - TurretPivot->GetComponentRotation().Yaw));
	return YawError <= FireAngleTolerance;
}

void ATDTowerBase::Fire(ATDEnemyBase* Target)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}

	FTDDamageInfo DamageInfo;
	DamageInfo.Amount = Damage * (1.0f + GetReceivedDamageBonus());
	DamageInfo.DamageType = TowerData->DamageType;
	DamageInfo.DamageCauser = this;

	FTDProjectileParams Params;
	Params.Speed = ProjectileSpeed;
	Params.SplashRadius = SplashRadius;
	Params.AffectedEnemyTags = TowerData->TargetableEnemyTags;
	Params.OnHitEffects = OnHitEffects;

	SpawnSubsystem->SpawnProjectile(TowerData->ProjectileClass, Muzzle->GetComponentTransform(), Target, DamageInfo,
		Params);
	if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
	{
		AudioSubsystem->PlaySound(FireSound);
	}
	NextFireTime = GetWorld()->GetTimeSeconds() + FireInterval;
}
