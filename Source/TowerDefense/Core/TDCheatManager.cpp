#include "Core/TDCheatManager.h"

#include "Core/TDGameState.h"
#include "Data/TDEnemyData.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Level/TDPath.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"
#include "TowerDefense.h"

namespace TDCheatManager
{
	constexpr float PathLineThickness = 8.0f;
	constexpr float PathEndRadius = 40.0f;
	constexpr int32 PathEndSegments = 12;
}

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

void UTDCheatManager::TDSetLives(int32 Lives)
{
	if (ATDGameState* GameState = GetWorld()->GetGameState<ATDGameState>())
	{
		GameState->SetLives(Lives);
	}
}

void UTDCheatManager::TDShowPaths()
{
	bShowPaths = !bShowPaths;
	FlushPersistentDebugLines(GetWorld());
	if (!bShowPaths)
	{
		return;
	}

	for (const ATDPath* Path : TActorRange<ATDPath>(GetWorld()))
	{
		const float PathLength = Path->GetPathLength();
		FVector PreviousPoint = Path->GetLocationAtDistance(0.0f);
		for (float Distance = DebugPathSampleStep; Distance < PathLength + DebugPathSampleStep;
			 Distance += DebugPathSampleStep)
		{
			const FVector Point = Path->GetLocationAtDistance(FMath::Min(Distance, PathLength));
			DrawDebugLine(GetWorld(), PreviousPoint, Point, FColor::Yellow, true, -1.0f, 0, TDCheatManager::PathLineThickness);
			PreviousPoint = Point;
		}
		DrawDebugSphere(GetWorld(), Path->GetLocationAtDistance(0.0f), TDCheatManager::PathEndRadius,
			TDCheatManager::PathEndSegments, FColor::Green, true);
		DrawDebugSphere(GetWorld(), Path->GetLocationAtDistance(PathLength), TDCheatManager::PathEndRadius,
			TDCheatManager::PathEndSegments, FColor::Red, true);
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
