#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CheatManager.h"
#include "TDCheatManager.generated.h"

class UTDEnemyData;

/**
 * Debug console commands. Available in non-shipping builds only.
 * Configured in BP_TDCheatManager (which enemy to spawn and how often).
 */
UCLASS(Blueprintable)
class TOWERDEFENSE_API UTDCheatManager : public UCheatManager
{
	GENERATED_BODY()

public:
	/** Spawns Count debug enemies on the first path in the level, one after another. */
	UFUNCTION(Exec)
	void TDSpawnEnemies(int32 Count = 1);

	/** Removes all enemies from the level. */
	UFUNCTION(Exec)
	void TDKillAllEnemies();

	/** Sets the player's lives. 0 triggers defeat. */
	UFUNCTION(Exec)
	void TDSetLives(int32 Lives);

	/** Adds gold (negative removes). */
	UFUNCTION(Exec)
	void TDAddGold(int32 Amount);

	/** Starts the next wave now, without the early call bonus. */
	UFUNCTION(Exec)
	void TDStartNextWave();

	/** Removes all enemies (ending the current wave) and starts the next wave. */
	UFUNCTION(Exec)
	void TDSkipWave();

	/** Ends the level with a victory. */
	UFUNCTION(Exec)
	void TDWin();

	/** Ends the level with a defeat. */
	UFUNCTION(Exec)
	void TDLose();

	/** Toggles free building: towers cost nothing. */
	UFUNCTION(Exec)
	void TDFreeBuild();

	/** Toggles drawing of all enemy paths. */
	UFUNCTION(Exec)
	void TDShowPaths();

	/** Deals physical damage to every enemy. */
	UFUNCTION(Exec)
	void TDDamageAllEnemies(float Amount);

	/** Toggles health numbers above enemies. */
	UFUNCTION(Exec)
	void TDShowEnemyHealth();

	/** Toggles tower range circles and lines to their current targets. */
	UFUNCTION(Exec)
	void TDShowTowerRanges();

	/** Toggles the build grid: green free, red blocked, blue occupied. */
	UFUNCTION(Exec)
	void TDShowGrid();

private:
	void SpawnNextEnemy();

	void DrawEnemyHealth();

	void DrawTowerRanges();

	void DrawGrid();

protected:
	/** Enemy type used by TDSpawnEnemies. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TObjectPtr<UTDEnemyData> DebugEnemyData;

	/** Distance between sampled points when drawing paths, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug", meta = (ClampMin = "10"))
	float DebugPathSampleStep = 50.0f;

	/** How often TDShowEnemyHealth, TDShowTowerRanges and TDShowGrid redraw, seconds. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug", meta = (ClampMin = "0.02"))
	float DebugRefreshInterval = 0.1f;

	/** Seconds between enemies spawned by TDSpawnEnemies. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug", meta = (ClampMin = "0.05"))
	float DebugSpawnInterval = 0.5f;

private:
	FTimerHandle SpawnTimerHandle;

	FTimerHandle EnemyHealthTimerHandle;

	FTimerHandle TowerRangesTimerHandle;

	FTimerHandle GridTimerHandle;

	int32 PendingSpawnCount = 0;

	bool bShowPaths = false;
};
