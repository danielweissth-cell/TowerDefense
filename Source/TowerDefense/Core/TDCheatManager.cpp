#include "Core/TDCheatManager.h"

#include "Data/TDEnemyData.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Level/TDPath.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"
#include "TowerDefense.h"

void UTDCheatManager::TDSpawnEnemies(int32 Count)
{
	if (!IsValid(DebugEnemyData))
	{
		UE_LOG(LogTD, Error, TEXT("TDSpawnEnemies: DebugEnemyData is not set in %s"), *GetClass()->GetName());
		return;
	}

	PendingSpawnCount += FMath::Max(Count, 0);
	if (!GetWorld()->GetTimerManager().IsTimerActive(SpawnTimerHandle))
	{
		GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this, &ThisClass::SpawnNextEnemy, DebugSpawnInterval,
			true, 0.0f);
	}
}

void UTDCheatManager::TDKillAllEnemies()
{
	PendingSpawnCount = 0;
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);

	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->DespawnAllEnemies();
	}
}

void UTDCheatManager::SpawnNextEnemy()
{
	TActorIterator<ATDPath> PathIterator(GetWorld());
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!PathIterator || !SpawnSubsystem || PendingSpawnCount <= 0)
	{
		if (!PathIterator)
		{
			UE_LOG(LogTD, Error, TEXT("TDSpawnEnemies: no ATDPath in the level"));
		}
		PendingSpawnCount = 0;
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	SpawnSubsystem->SpawnEnemy(DebugEnemyData, *PathIterator);
	--PendingSpawnCount;
}
