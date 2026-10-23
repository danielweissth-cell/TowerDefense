#include "Towers/TDTowerBase.h"

#include "Combat/TDDamageInfo.h"
#include "Combat/TDHealthComponent.h"
#include "Combat/TDStatusEffectComponent.h"
#include "Core/TDWorldSettings.h"
#include "Components/StaticMeshComponent.h"
#include "Data/TDLevelData.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDBuildGridSubsystem.h"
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

	FoundationMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FoundationMesh"));
	FoundationMesh->SetupAttachment(Root);
	FoundationMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FoundationMesh->SetVisibility(false);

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
	UpdateFoundation();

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
	for (const FTDTowerPart& Part : LevelLooks[LevelIndex].Parts)
	{
		if (!IsValid(Part.Mesh))
		{
			continue;
		}

		// Placed by its bounds: bottom on the stack, centered on the tower, wherever the model's pivot is.
		const float Scale = BodyScale * Part.Scale;
		const FBox Bounds = Part.Mesh->GetBoundingBox();
		const FVector Center = Bounds.GetCenter();
		const FVector Location(-Center.X * Scale, -Center.Y * Scale, Height - Bounds.Min.Z * Scale);
		UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this);
		Component->SetStaticMesh(Part.Mesh);
		Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Component->SetupAttachment(Root);
		Component->SetRelativeLocationAndRotation(Location + Part.Offset, FRotator::ZeroRotator);
		Component->SetRelativeScale3D(FVector(Scale));
		Component->RegisterComponent();
		BodyComponents.Add(Component);

		Height += (Bounds.Max.Z - Bounds.Min.Z) * Scale;
	}
	TurretPivot->SetRelativeLocation(FVector(0.0f, 0.0f, Height));
}

void ATDTowerBase::UpdateFoundation()
{
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorld()->GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	FIntPoint Cell;
	const bool bOnWater = Grid && Grid->WorldToCell(GetActorLocation(), Cell) && Grid->IsWater(Cell);
	UStaticMesh* const Mesh = IsValid(LevelData) ? LevelData->WaterFoundation.Mesh.Get() : nullptr;
	if (!bOnWater || !IsValid(Mesh))
	{
		ensureMsgf(!bOnWater, TEXT("%s stands on water, but the level has no WaterFoundation mesh"), *GetName());
		FoundationMesh->SetVisibility(false);
		return;
	}

	// Centered under the tower with its top at the tower's foot, wherever the model's pivot is.
	const FTDTowerPart& Foundation = LevelData->WaterFoundation;
	const FBox Bounds = Mesh->GetBoundingBox();
	const FVector Center = Bounds.GetCenter();
	FoundationMesh->SetStaticMesh(Mesh);
	FoundationMesh->SetRelativeLocation(
		FVector(-Center.X, -Center.Y, -Bounds.Max.Z) * Foundation.Scale + Foundation.Offset);
	FoundationMesh->SetRelativeScale3D(FVector(Foundation.Scale));
	FoundationMesh->SetVisibility(true);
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
	AuraRangeBonus = Stats->AuraRangeBonus;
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

float ATDTowerBase::GetAttackRange() const
{
	return Range * (1.0f + GetReceivedRangeBonus());
}

const ATDTowerBase* ATDTowerBase::FindDamageAuraSource() const
{
	return FindBestAuraSource(&ThisClass::AuraDamageBonus);
}

const ATDTowerBase* ATDTowerBase::FindRangeAuraSource() const
{
	return FindBestAuraSource(&ThisClass::AuraRangeBonus);
}

float ATDTowerBase::GetReceivedDamageBonus() const
{
	const ATDTowerBase* Source = FindDamageAuraSource();
	return Source ? Source->AuraDamageBonus : 0.0f;
}

float ATDTowerBase::GetReceivedRangeBonus() const
{
	const ATDTowerBase* Source = FindRangeAuraSource();
	return Source ? Source->AuraRangeBonus : 0.0f;
}

const ATDTowerBase* ATDTowerBase::FindBestAuraSource(float ATDTowerBase::*Bonus) const
{
	const UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem || bIsPreview)
	{
		return nullptr;
	}

	// Reach uses the supporter's own Range, so supporters do not widen each other's auras.
	const ATDTowerBase* Best = nullptr;
	for (const ATDTowerBase* Other : SpawnSubsystem->GetActiveTowers())
	{
		if (IsValid(Other) && Other != this && Other->*Bonus > (Best ? Best->*Bonus : 0.0f)
			&& FVector::DistSquared2D(Other->GetActorLocation(), GetActorLocation()) <= FMath::Square(Other->Range))
		{
			Best = Other;
		}
	}
	return Best;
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
	const float RangeSquared = FMath::Square(GetAttackRange());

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
	const bool bChanged = CurrentTarget.Get() != NewTarget;
	CurrentTarget = NewTarget;
	SetActorTickEnabled(NewTarget != nullptr);
	if (bChanged)
	{
		HandleTargetChanged(NewTarget);
	}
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

	const FTDDamageInfo DamageInfo = MakeDamageInfo();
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
	StartFireCooldown();
}

FTDDamageInfo ATDTowerBase::MakeDamageInfo()
{
	FTDDamageInfo DamageInfo;
	DamageInfo.Amount = Damage * (1.0f + GetReceivedDamageBonus());
	DamageInfo.DamageType = TowerData->DamageType;
	DamageInfo.DamageCauser = this;
	return DamageInfo;
}

void ATDTowerBase::HitEnemy(ATDEnemyBase* Enemy, const FTDDamageInfo& DamageInfo) const
{
	Enemy->GetHealthComponent()->ApplyDamage(DamageInfo);
	if (Enemy->GetHealthComponent()->IsDead())
	{
		return;
	}

	for (const FTDStatusEffectSpec& Effect : OnHitEffects)
	{
		Enemy->GetStatusEffectComponent()->ApplyEffect(Effect, DamageInfo.DamageCauser.Get());
	}
}

void ATDTowerBase::StartFireCooldown()
{
	NextFireTime = GetWorld()->GetTimeSeconds() + FireInterval;
}
