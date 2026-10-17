#include "Systems/TDSpawnSubsystem.h"

#include "Combat/TDDamageInfo.h"
#include "Data/TDEnemyData.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Level/TDPath.h"
#include "TowerDefense.h"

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
