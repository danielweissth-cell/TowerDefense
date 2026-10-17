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

private:
	void SpawnNextEnemy();

protected:
	/** Enemy type used by TDSpawnEnemies. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TObjectPtr<UTDEnemyData> DebugEnemyData;

	/** Seconds between enemies spawned by TDSpawnEnemies. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug", meta = (ClampMin = "0.05"))
	float DebugSpawnInterval = 0.5f;

private:
	FTimerHandle SpawnTimerHandle;

	int32 PendingSpawnCount = 0;
};
