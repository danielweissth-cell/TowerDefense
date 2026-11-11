#pragma once

#include "CoreMinimal.h"
#include "Core/TDChanceOverride.h"
#include "Data/TDWaveTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDWaveSubsystem.generated.h"

class ATDEnemyBase;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnWaveEvent, int32 /*WaveIndex*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnWaveCountdown, int32 /*SecondsLeft*/);
DECLARE_MULTICAST_DELEGATE(FTDOnAllWavesCompleted);
DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnSecretBossSpawned, ATDEnemyBase* /*Boss*/);

/**
 * Runs the waves of the level from UTDLevelData: spawns enemies through UTDSpawnSubsystem on timers,
 * detects the end of each wave and counts down to the next one (DECISIONS #60).
 * Knows nothing about gold or victory: ATDGameMode listens to its events.
 */
UCLASS()
class TOWERDEFENSE_API UTDWaveSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	/** Starts the next wave now (cancels the countdown). Returns false if there is none or a wave is running. */
	bool StartNextWave();

	/** Stops spawning and the countdown for good (match over). */
	void StopWaves();

	/** True if the next wave may be started now: none is running, one remains and waves are not stopped. */
	bool CanStartNextWave() const;

	/** Whole seconds left on the countdown to the next wave, or -1 if no countdown is running. */
	int32 GetSecondsUntilNextWave() const;

	/** Index of the current (or last finished) wave, -1 before the first. */
	int32 GetCurrentWaveIndex() const { return CurrentWaveIndex; }

	int32 GetWaveCount() const { return Waves.Num(); }

	bool IsWaveInProgress() const { return bIsWaveInProgress; }

	FTDOnWaveEvent OnWaveStarted;
	FTDOnWaveEvent OnWaveCompleted;

	/** Broadcast once per second during the countdown, and with -1 when it stops. */
	FTDOnWaveCountdown OnCountdownChanged;

	FTDOnAllWavesCompleted OnAllWavesCompleted;

	/** The secret boss came instead of a wave's boss (the HUD announces it). */
	FTDOnSecretBossSpawned OnSecretBossSpawned;

	void SetSecretBossOverride(ETDChanceOverride InOverride) { SecretBossOverride = InOverride; }

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	void StartGroup(int32 GroupIndex);

	void SpawnFromGroup(int32 GroupIndex);

	/** The secret boss of the game rules when it replaces this boss, else nullptr. */
	UTDEnemyData* RollSecretBoss(const UTDEnemyData* Enemy) const;

	void HandleEnemyRemoved(ATDEnemyBase* Enemy);

	void HandleEnemyReleased(ATDEnemyBase* Enemy, ATDEnemyBase* Spawner);

	/** Finishes the wave if everything was spawned and no wave enemy is left. */
	void CheckWaveCompleted();

	void StartCountdown();

	void TickCountdown();

	void StopCountdown();

	TArray<FTDWave> Waves;

	ETDChanceOverride SecretBossOverride = ETDChanceOverride::Normal;

	float TimeBetweenWaves = 0.0f;

	int32 CurrentWaveIndex = -1;

	bool bIsWaveInProgress = false;

	bool bIsStopped = false;

	/** Enemies of the current wave still to be spawned. */
	int32 PendingSpawnCount = 0;

	/** Spawned enemies of the current wave still on the level. */
	TSet<TWeakObjectPtr<ATDEnemyBase>> AliveWaveEnemies;

	/** Remaining spawns per group of the current wave. */
	TArray<int32> GroupSpawnsLeft;

	TArray<FTimerHandle> GroupTimerHandles;

	FTimerHandle CountdownTimerHandle;

	int32 CountdownSecondsLeft = -1;
};
