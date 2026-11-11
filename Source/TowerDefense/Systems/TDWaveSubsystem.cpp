#include "Systems/TDWaveSubsystem.h"

#include "Core/TDGameMode.h"
#include "Core/TDGameplayTags.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDEnemyData.h"
#include "Data/TDGameRulesData.h"
#include "Data/TDLevelData.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Level/TDPath.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TimerManager.h"
#include "TowerDefense.h"

namespace TDWaves
{
	constexpr float CountdownStepSeconds = 1.0f;
}

void UTDWaveSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(InWorld.GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	if (!IsValid(LevelData))
	{
		return;
	}

	Waves = LevelData->Waves;
	TimeBetweenWaves = LevelData->TimeBetweenWaves;
	if (Waves.IsEmpty())
	{
		UE_LOG(LogTD, Warning, TEXT("%s has no waves"), *LevelData->GetName());
	}

	if (UTDSpawnSubsystem* SpawnSubsystem = InWorld.GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->OnEnemyRemoved.AddUObject(this, &ThisClass::HandleEnemyRemoved);
		SpawnSubsystem->OnEnemyReleased.AddUObject(this, &ThisClass::HandleEnemyReleased);
	}
}

bool UTDWaveSubsystem::StartNextWave()
{
	if (!CanStartNextWave())
	{
		return false;
	}

	StopCountdown();
	++CurrentWaveIndex;
	bIsWaveInProgress = true;

	const FTDWave& Wave = Waves[CurrentWaveIndex];
	PendingSpawnCount = 0;
	GroupSpawnsLeft.Reset();
	GroupTimerHandles.SetNum(Wave.Groups.Num());
	for (int32 GroupIndex = 0; GroupIndex < Wave.Groups.Num(); ++GroupIndex)
	{
		const FTDWaveGroup& Group = Wave.Groups[GroupIndex];
		GroupSpawnsLeft.Add(Group.Count);
		PendingSpawnCount += Group.Count;

		if (Group.StartDelay > 0.0f)
		{
			GetWorld()->GetTimerManager().SetTimer(GroupTimerHandles[GroupIndex],
				FTimerDelegate::CreateUObject(this, &ThisClass::StartGroup, GroupIndex), Group.StartDelay, false);
		}
		else
		{
			StartGroup(GroupIndex);
		}
	}

	UE_LOG(LogTD, Log, TEXT("Wave %d of %d started (%d enemies)"), CurrentWaveIndex + 1, Waves.Num(),
		PendingSpawnCount);
	OnWaveStarted.Broadcast(CurrentWaveIndex);

	// A wave without enemies ends at once.
	CheckWaveCompleted();
	return true;
}

void UTDWaveSubsystem::StopWaves()
{
	bIsStopped = true;
	StopCountdown();
	for (FTimerHandle& Handle : GroupTimerHandles)
	{
		GetWorld()->GetTimerManager().ClearTimer(Handle);
	}
	PendingSpawnCount = 0;
}

bool UTDWaveSubsystem::CanStartNextWave() const
{
	return !bIsStopped && !bIsWaveInProgress && Waves.IsValidIndex(CurrentWaveIndex + 1);
}

int32 UTDWaveSubsystem::GetSecondsUntilNextWave() const
{
	return CountdownSecondsLeft;
}

bool UTDWaveSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDWaveSubsystem::StartGroup(int32 GroupIndex)
{
	const FTDWaveGroup& Group = Waves[CurrentWaveIndex].Groups[GroupIndex];
	SpawnFromGroup(GroupIndex);
	if (GroupSpawnsLeft[GroupIndex] > 0)
	{
		GetWorld()->GetTimerManager().SetTimer(GroupTimerHandles[GroupIndex],
			FTimerDelegate::CreateUObject(this, &ThisClass::SpawnFromGroup, GroupIndex),
			FMath::Max(Group.SpawnInterval, UE_KINDA_SMALL_NUMBER), true);
	}
}

void UTDWaveSubsystem::SpawnFromGroup(int32 GroupIndex)
{
	if (bIsStopped || GroupSpawnsLeft[GroupIndex] <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(GroupTimerHandles[GroupIndex]);
		return;
	}

	const FTDWaveGroup& Group = Waves[CurrentWaveIndex].Groups[GroupIndex];
	--GroupSpawnsLeft[GroupIndex];
	--PendingSpawnCount;
	if (GroupSpawnsLeft[GroupIndex] <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(GroupTimerHandles[GroupIndex]);
	}

	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	UTDEnemyData* SecretBoss = RollSecretBoss(Group.Enemy);
	UTDEnemyData* EnemyData = SecretBoss ? SecretBoss : Group.Enemy.Get();
	ATDPath* Path = IsValid(EnemyData) ? ATDPath::FindRouteFor(GetWorld(), EnemyData->EnemyTags, Group.PathId) : nullptr;
	if (!Path && SecretBoss)
	{
		// The replaced boss may fly an air route; the secret boss takes any route it can travel.
		Path = ATDPath::FindRouteFor(GetWorld(), EnemyData->EnemyTags, NAME_None);
	}
	ATDEnemyBase* Enemy = SpawnSubsystem && Path ? SpawnSubsystem->SpawnEnemy(EnemyData, Path) : nullptr;
	if (Enemy)
	{
		AliveWaveEnemies.Add(Enemy);
		if (SecretBoss)
		{
			OnSecretBossSpawned.Broadcast(Enemy);
		}
	}
	else
	{
		UE_LOG(LogTD, Error, TEXT("Wave %d group %d: could not spawn an enemy (data or path '%s' missing)"),
			CurrentWaveIndex + 1, GroupIndex + 1, *Group.PathId.ToString());
		CheckWaveCompleted();
	}
}

UTDEnemyData* UTDWaveSubsystem::RollSecretBoss(const UTDEnemyData* Enemy) const
{
	const ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	const UTDGameRulesData* Rules = GameMode ? GameMode->GetGameRules() : nullptr;
	if (!IsValid(Enemy) || !Enemy->EnemyTags.HasTag(TDGameplayTags::Enemy_Boss) || !Rules || !Rules->bFanMadeContent
		|| !IsValid(Rules->SecretBoss) || Rules->SecretBoss == Enemy)
	{
		return nullptr;
	}
	return FMath::FRand() < TDChanceOverride::Apply(SecretBossOverride, Rules->SecretBossChance) ? Rules->SecretBoss.Get() : nullptr;
}

void UTDWaveSubsystem::HandleEnemyReleased(ATDEnemyBase* Enemy, ATDEnemyBase* Spawner)
{
	// Drones of a wave enemy keep the wave going until they are gone too.
	if (AliveWaveEnemies.Contains(Spawner))
	{
		AliveWaveEnemies.Add(Enemy);
	}
}

void UTDWaveSubsystem::HandleEnemyRemoved(ATDEnemyBase* Enemy)
{
	if (AliveWaveEnemies.Remove(Enemy) > 0)
	{
		CheckWaveCompleted();
	}
}

void UTDWaveSubsystem::CheckWaveCompleted()
{
	if (!bIsWaveInProgress || PendingSpawnCount > 0 || !AliveWaveEnemies.IsEmpty())
	{
		return;
	}

	bIsWaveInProgress = false;
	UE_LOG(LogTD, Log, TEXT("Wave %d of %d completed"), CurrentWaveIndex + 1, Waves.Num());
	OnWaveCompleted.Broadcast(CurrentWaveIndex);

	if (Waves.IsValidIndex(CurrentWaveIndex + 1))
	{
		StartCountdown();
	}
	else
	{
		OnAllWavesCompleted.Broadcast();
	}
}

void UTDWaveSubsystem::StartCountdown()
{
	if (bIsStopped)
	{
		return;
	}

	CountdownSecondsLeft = FMath::CeilToInt32(TimeBetweenWaves);
	OnCountdownChanged.Broadcast(CountdownSecondsLeft);
	GetWorld()->GetTimerManager().SetTimer(
		CountdownTimerHandle, this, &ThisClass::TickCountdown, TDWaves::CountdownStepSeconds, true);
}

void UTDWaveSubsystem::TickCountdown()
{
	--CountdownSecondsLeft;
	if (CountdownSecondsLeft <= 0)
	{
		StartNextWave();
		return;
	}
	OnCountdownChanged.Broadcast(CountdownSecondsLeft);
}

void UTDWaveSubsystem::StopCountdown()
{
	GetWorld()->GetTimerManager().ClearTimer(CountdownTimerHandle);
	if (CountdownSecondsLeft >= 0)
	{
		CountdownSecondsLeft = -1;
		OnCountdownChanged.Broadcast(CountdownSecondsLeft);
	}
}
