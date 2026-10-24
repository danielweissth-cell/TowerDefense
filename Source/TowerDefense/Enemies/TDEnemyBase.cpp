#include "Enemies/TDEnemyBase.h"

#include "Combat/TDHealthComponent.h"
#include "Combat/TDStatusEffectComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/TDGameplayTags.h"
#include "Data/TDEnemyData.h"
#include "Data/TDEnemyStatsRow.h"
#include "Level/TDPath.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "NiagaraComponent.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"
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

	ShieldMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShieldMesh"));
	ShieldMesh->SetupAttachment(Root);
	ShieldMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	ShieldMesh->SetGenerateOverlapEvents(false);
	ShieldMesh->SetCastShadow(false);
	ShieldMesh->SetVisibility(false);

	HealthComponent = CreateDefaultSubobject<UTDHealthComponent>(TEXT("HealthComponent"));
	StatusEffectComponent = CreateDefaultSubobject<UTDStatusEffectComponent>(TEXT("StatusEffectComponent"));

	// Burning is listed first, so it shows over a slow.
	StatusTintColors.Add(TDGameplayTags::Status_Burning, FLinearColor(1.0f, 0.35f, 0.0f));
	StatusTintColors.Add(TDGameplayTags::Status_Slowed, FLinearColor(0.2f, 0.5f, 1.0f));
}

void ATDEnemyBase::Initialize(UTDEnemyData* InEnemyData, ATDPath* InPath, float InStartDistance, float InLateralOffset)
{
	ensureMsgf(!HasActorBegunPlay(), TEXT("Initialize must be called before BeginPlay"));

	EnemyData = InEnemyData;
	Path = InPath;
	DistanceAlongPath = InStartDistance;
	LateralOffset = InLateralOffset;
}

float ATDEnemyBase::GetTimeUntilNextRelease() const
{
	return GetWorldTimerManager().IsTimerActive(ReleaseTimerHandle)
		? GetWorldTimerManager().GetTimerRemaining(ReleaseTimerHandle)
		: -1.0f;
}

void ATDEnemyBase::ReleaseEnemies()
{
	const FTDEnemyStatsRow* Stats = EnemyData->FindStats();
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!Stats || !SpawnSubsystem)
	{
		return;
	}

	// Evenly on a ring: the along-path part becomes the start distance, the sideways part a lasting offset.
	for (int32 Index = 0; Index < Stats->SpawnCount; ++Index)
	{
		const float Angle = 2.0f * UE_PI * Index / Stats->SpawnCount;
		const float StartDistance =
			FMath::Clamp(DistanceAlongPath + ReleaseRadius * FMath::Cos(Angle), 0.0f, Path->GetPathLength());
		SpawnSubsystem->SpawnEnemy(
			EnemyData->SpawnedEnemy, Path, StartDistance, this, ReleaseRadius * FMath::Sin(Angle));
	}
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
	StatusEffectComponent->OnEffectsChanged.AddDynamic(this, &ThisClass::UpdateStatusTint);
	StatusEffectComponent->OnEffectsChanged.AddDynamic(this, &ThisClass::UpdateStatusParticles);

	MeshBaseLocation = Mesh->GetRelativeLocation();
	CreateExtraParts();
	HealthComponent->SetDamageResistances(Stats->DamageResistances);
	HealthComponent->InitializeHealth(Stats->MaxHealth);
	HealthComponent->OnShieldChanged.AddDynamic(this, &ThisClass::HandleShieldChanged);
	HealthComponent->InitializeShield(
		Stats->MaxShield, Stats->ShieldRegenDelay, Stats->ShieldRegenPerSecond, Stats->ShieldRestoreInterval);
	if (IsValid(EnemyData->SpawnedEnemy) && Stats->SpawnInterval > 0.0f && Stats->SpawnCount > 0)
	{
		GetWorldTimerManager().SetTimer(
			ReleaseTimerHandle, this, &ThisClass::ReleaseEnemies, Stats->SpawnInterval, true);
	}

	// DistanceAlongPath comes from Initialize: 0 for wave enemies, the spawner's place for released ones.
	UpdateLocationOnPath();
	SetActorTickEnabled(true);
}

void ATDEnemyBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float PathLength = Path->GetPathLength();
	const float Speed = MoveSpeed * StatusEffectComponent->GetMoveSpeedMultiplier();
	DistanceAlongPath = FMath::Min(DistanceAlongPath + Speed * DeltaSeconds, PathLength);
	UpdateLocationOnPath();
	UpdateHop();

	if (DistanceAlongPath >= PathLength && !bHasReachedPathEnd)
	{
		bHasReachedPathEnd = true;
		SetActorTickEnabled(false);
		GetWorldTimerManager().ClearTimer(ReleaseTimerHandle);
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

	const float Speed = MoveSpeed * StatusEffectComponent->GetMoveSpeedMultiplier();
	const float Distance = FMath::Min(DistanceAlongPath + Speed * Seconds, Path->GetPathLength());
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
	StatusEffectComponent->GetActiveEffectTags(TagContainer);
}

void ATDEnemyBase::UpdateLocationOnPath()
{
	// Only yaw: enemies stay upright on slopes.
	const FRotator Facing(0.0f, Path->GetRotationAtDistance(DistanceAlongPath).Yaw, 0.0f);
	const FVector Sideways = Facing.RotateVector(FVector(0.0f, LateralOffset, 0.0f));
	SetActorLocationAndRotation(Path->GetLocationAtDistance(DistanceAlongPath) + Sideways, Facing);
}

void ATDEnemyBase::HandleShieldChanged(UTDHealthComponent* ChangedHealthComponent, float Shield, float MaxShield)
{
	ShieldMesh->SetVisibility(Shield > 0.0f);
}

void ATDEnemyBase::HandleDied(UTDHealthComponent* DeadHealthComponent, const FTDDamageInfo& KillingBlow)
{
	SetActorTickEnabled(false);
	GetWorldTimerManager().ClearTimer(ReleaseTimerHandle);
	StatusEffectComponent->ClearEffects();
	OnKilled.Broadcast(this, KillingBlow);
}

void ATDEnemyBase::UpdateStatusTint()
{
	FGameplayTagContainer ActiveTags;
	StatusEffectComponent->GetActiveEffectTags(ActiveTags);
	const FLinearColor* Color = nullptr;
	for (const TPair<FGameplayTag, FLinearColor>& Pair : StatusTintColors)
	{
		if (ActiveTags.HasTagExact(Pair.Key))
		{
			Color = &Pair.Value;
			break;
		}
	}

	if (Color && StatusOverlayMaterial && !StatusOverlay)
	{
		StatusOverlay = UMaterialInstanceDynamic::Create(StatusOverlayMaterial, this);
		StatusOverlay->SetScalarParameterValue(TEXT("Opacity"), StatusOverlayOpacity);
	}
	if (Color && StatusOverlay)
	{
		StatusOverlay->SetVectorParameterValue(TEXT("Color"), *Color);
	}

	TArray<UStaticMeshComponent*> Models;
	GetComponents<UStaticMeshComponent>(Models);
	for (UStaticMeshComponent* Model : Models)
	{
		Model->SetOverlayMaterial(Color ? StatusOverlay.Get() : nullptr);
	}
}

void ATDEnemyBase::UpdateStatusParticles()
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}

	FGameplayTagContainer ActiveTags;
	StatusEffectComponent->GetActiveEffectTags(ActiveTags);
	for (const TPair<FGameplayTag, TObjectPtr<UNiagaraSystem>>& Pair : StatusParticleEffects)
	{
		const bool bStatusActive = ActiveTags.HasTagExact(Pair.Key);
		const TObjectPtr<UNiagaraComponent>* Running = ActiveStatusParticles.Find(Pair.Key);
		if (bStatusActive && !Running)
		{
			// Attached to the root, not the mesh: the mesh scale would shrink the effect.
			const FVector RelativeLocation = GetActorTransform().InverseTransformPosition(GetAimLocation());
			if (UNiagaraComponent* Effect =
					SpawnSubsystem->SpawnAttachedParticleEffect(Pair.Value, Root, RelativeLocation, EffectScale))
			{
				ActiveStatusParticles.Add(Pair.Key, Effect);
			}
		}
		else if (!bStatusActive && Running)
		{
			SpawnSubsystem->StopParticleEffect(*Running);
			ActiveStatusParticles.Remove(Pair.Key);
		}
	}
}

void ATDEnemyBase::CreateExtraParts()
{
	for (const FTDEnemyPart& Part : ExtraParts)
	{
		if (!IsValid(Part.Mesh))
		{
			continue;
		}

		UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this);
		Component->SetStaticMesh(Part.Mesh);
		Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Component->SetupAttachment(Mesh);
		Component->SetRelativeTransform(Part.Transform);
		Component->RegisterComponent();
	}
}

void ATDEnemyBase::UpdateHop()
{
	if (HopHeight <= 0.0f)
	{
		return;
	}

	// The phase follows the distance walked, so a slowed enemy also hops slower.
	const float Wave = FMath::Sin(PI * DistanceAlongPath / HopLength);
	const float Height = bHopTouchesGround ? FMath::Abs(Wave) : 0.5f * (Wave + 1.0f);
	Mesh->SetRelativeLocation(MeshBaseLocation + FVector(0.0f, 0.0f, HopHeight * Height));
}
