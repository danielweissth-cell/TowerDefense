#include "Systems/TDSpawnSubsystem.h"

#include "Combat/TDDamageInfo.h"
#include "Data/TDEnemyData.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Level/TDPath.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "TowerDefense.h"
#include "Data/TDTowerData.h"
#include "Towers/TDProjectile.h"
#include "Towers/TDTowerBase.h"

ATDEnemyBase* UTDSpawnSubsystem::SpawnEnemy(UTDEnemyData* EnemyData, ATDPath* Path, float StartDistance,
	ATDEnemyBase* Spawner, float LateralOffset)
{
	if (!IsValid(EnemyData) || !IsValid(Path))
	{
		UE_LOG(LogTD, Error, TEXT("SpawnEnemy: enemy data or path is invalid"));
		return nullptr;
	}

	if (!EnemyData->EnemyClass)
	{
		UE_LOG(LogTD, Error, TEXT("SpawnEnemy: EnemyClass is not set in %s"), *EnemyData->GetName());
		return nullptr;
	}

	const FTransform SpawnTransform(Path->GetLocationAtDistance(StartDistance));
	ATDEnemyBase* Enemy = GetWorld()->SpawnActorDeferred<ATDEnemyBase>(EnemyData->EnemyClass, SpawnTransform, nullptr,
		nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (!IsValid(Enemy))
	{
		return nullptr;
	}

	Enemy->Initialize(EnemyData, Path, StartDistance, LateralOffset);
	Enemy->OnReachedPathEnd.AddUObject(this, &ThisClass::HandleEnemyReachedPathEnd);
	Enemy->OnKilled.AddUObject(this, &ThisClass::HandleEnemyKilled);
	Enemy->OnEvaded.AddUObject(this, &ThisClass::HandleEnemyEvaded);
	ActiveEnemies.Add(Enemy);
	Enemy->FinishSpawning(SpawnTransform);
	if (Spawner)
	{
		OnEnemyReleased.Broadcast(Enemy, Spawner);
	}
	return Enemy;
}

void UTDSpawnSubsystem::DespawnEnemy(ATDEnemyBase* Enemy)
{
	if (!IsValid(Enemy))
	{
		return;
	}

	ActiveEnemies.Remove(Enemy);
	Enemy->OnReachedPathEnd.RemoveAll(this);
	Enemy->OnKilled.RemoveAll(this);
	OnEnemyRemoved.Broadcast(Enemy);
	Enemy->Destroy();
}

void UTDSpawnSubsystem::DespawnAllEnemies()
{
	// Copy: DespawnEnemy modifies ActiveEnemies.
	const TArray<TObjectPtr<ATDEnemyBase>> EnemiesToRemove = ActiveEnemies;
	for (ATDEnemyBase* Enemy : EnemiesToRemove)
	{
		DespawnEnemy(Enemy);
	}
}

ATDProjectile* UTDSpawnSubsystem::SpawnProjectile(TSubclassOf<ATDProjectile> ProjectileClass,
	const FTransform& SpawnTransform, ATDEnemyBase* Target, const FTDDamageInfo& DamageInfo,
	const FTDProjectileParams& Params)
{
	if (!ProjectileClass)
	{
		UE_LOG(LogTD, Error, TEXT("SpawnProjectile: ProjectileClass is not set"));
		return nullptr;
	}

	ATDProjectile* Projectile = GetWorld()->SpawnActorDeferred<ATDProjectile>(ProjectileClass, SpawnTransform, nullptr,
		nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (!IsValid(Projectile))
	{
		return nullptr;
	}

	Projectile->Initialize(Target, DamageInfo, Params);
	Projectile->OnFinished.AddUObject(this, &ThisClass::HandleProjectileFinished);
	Projectile->FinishSpawning(SpawnTransform);
	return Projectile;
}

void UTDSpawnSubsystem::DespawnProjectile(ATDProjectile* Projectile)
{
	if (IsValid(Projectile))
	{
		Projectile->OnFinished.RemoveAll(this);
		Projectile->Destroy();
	}
}

ATDTowerBase* UTDSpawnSubsystem::SpawnTower(UTDTowerData* TowerData, const FTransform& SpawnTransform,
	bool bAsPreview)
{
	if (!IsValid(TowerData) || !TowerData->TowerClass)
	{
		UE_LOG(LogTD, Error, TEXT("SpawnTower: tower data or its TowerClass is not set"));
		return nullptr;
	}

	ATDTowerBase* Tower = GetWorld()->SpawnActorDeferred<ATDTowerBase>(TowerData->TowerClass, SpawnTransform, nullptr,
		nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (!IsValid(Tower))
	{
		return nullptr;
	}

	Tower->Initialize(TowerData, bAsPreview);
	Tower->FinishSpawning(SpawnTransform);
	if (!bAsPreview)
	{
		ActiveTowers.Add(Tower);
	}
	return Tower;
}

void UTDSpawnSubsystem::DespawnTower(ATDTowerBase* Tower)
{
	if (IsValid(Tower))
	{
		ActiveTowers.Remove(Tower);
		Tower->Destroy();
	}
}

AActor* UTDSpawnSubsystem::SpawnEffect(TSubclassOf<AActor> EffectClass, const FTransform& SpawnTransform)
{
	if (!EffectClass)
	{
		UE_LOG(LogTD, Error, TEXT("SpawnEffect: EffectClass is not set"));
		return nullptr;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	return GetWorld()->SpawnActor<AActor>(EffectClass, SpawnTransform, SpawnParameters);
}

void UTDSpawnSubsystem::DespawnEffect(AActor* Effect)
{
	if (IsValid(Effect))
	{
		Effect->Destroy();
	}
}

void UTDSpawnSubsystem::SpawnParticleEffect(UNiagaraSystem* System, const FVector& Location, float Scale)
{
	if (!System)
	{
		return;
	}

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), System, Location, FRotator::ZeroRotator, FVector(Scale),
		/*bAutoDestroy*/ true, /*bAutoActivate*/ true, ENCPoolMethod::AutoRelease);
}

UNiagaraComponent* UTDSpawnSubsystem::SpawnAttachedParticleEffect(UNiagaraSystem* System, USceneComponent* AttachTo,
	const FVector& RelativeLocation, float Scale)
{
	if (!System || !IsValid(AttachTo))
	{
		return nullptr;
	}

	return UNiagaraFunctionLibrary::SpawnSystemAttached(System, AttachTo, NAME_None, RelativeLocation,
		FRotator::ZeroRotator, FVector(Scale), EAttachLocation::KeepRelativeOffset, /*bAutoDestroy*/ true,
		ENCPoolMethod::None);
}

void UTDSpawnSubsystem::StopParticleEffect(UNiagaraComponent* Effect)
{
	if (IsValid(Effect))
	{
		Effect->Deactivate();
	}
}

bool UTDSpawnSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDSpawnSubsystem::HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy)
{
	OnEnemyReachedPathEnd.Broadcast(Enemy);
	DespawnEnemy(Enemy);
}

void UTDSpawnSubsystem::HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow)
{
	SpawnParticleEffect(Enemy->GetDeathEffect(), Enemy->GetAimLocation(), Enemy->GetEffectScale());
	OnEnemyKilled.Broadcast(Enemy, KillingBlow);
	DespawnEnemy(Enemy);
}

void UTDSpawnSubsystem::HandleEnemyEvaded(ATDEnemyBase* Enemy)
{
	OnEnemyEvaded.Broadcast(Enemy);
}

void UTDSpawnSubsystem::HandleProjectileFinished(ATDProjectile* Projectile)
{
	DespawnProjectile(Projectile);
}
