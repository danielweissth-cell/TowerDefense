#include "Systems/TDSpawnSubsystem.h"

#include "Combat/TDDamageInfo.h"
#include "Data/TDEnemyData.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Level/TDPath.h"
#include "TowerDefense.h"
#include "Towers/TDProjectile.h"

ATDEnemyBase* UTDSpawnSubsystem::SpawnEnemy(UTDEnemyData* EnemyData, ATDPath* Path)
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

	const FTransform SpawnTransform(Path->GetLocationAtDistance(0.0f));
	ATDEnemyBase* Enemy = GetWorld()->SpawnActorDeferred<ATDEnemyBase>(EnemyData->EnemyClass, SpawnTransform, nullptr,
		nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (!IsValid(Enemy))
	{
		return nullptr;
	}

	Enemy->Initialize(EnemyData, Path);
	Enemy->OnReachedPathEnd.AddUObject(this, &ThisClass::HandleEnemyReachedPathEnd);
	Enemy->OnKilled.AddUObject(this, &ThisClass::HandleEnemyKilled);
	ActiveEnemies.Add(Enemy);
	Enemy->FinishSpawning(SpawnTransform);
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
	const FTransform& SpawnTransform, ATDEnemyBase* Target, const FTDDamageInfo& DamageInfo, float Speed)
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

	Projectile->Initialize(Target, DamageInfo, Speed);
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
	OnEnemyKilled.Broadcast(Enemy, KillingBlow);
	DespawnEnemy(Enemy);
}

void UTDSpawnSubsystem::HandleProjectileFinished(ATDProjectile* Projectile)
{
	DespawnProjectile(Projectile);
}
