#pragma once

#include "CoreMinimal.h"
#include "Combat/TDStatusEffectSpec.h"
#include "GameFramework/CheatManager.h"
#include "TDCheatManager.generated.h"

class UNiagaraSystem;
class USoundBase;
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
	/** Names TDSpawnEnemies accepts, one per enemy of DebugEnemies (Militia, Harpy...). */
	TArray<FString> GetDebugEnemyNames() const;

	/**
	 * Spawns Count enemies one after another on a route that fits them (road or air).
	 * EnemyName is the end of the data asset name (Harpy for DA_Enemy_Harpy); empty = the first of DebugEnemies.
	 * Interval is the seconds between enemies; 0 = DebugSpawnInterval. Applies when no spawn is running.
	 */
	UFUNCTION(Exec)
	void TDSpawnEnemies(int32 Count = 1, const FString& EnemyName = TEXT(""), float Interval = 0.0f);

	/** Overrides the enemies' evasion: always (every direct hit dodged), never, or normal (chance from the stats). */
	UFUNCTION(Exec)
	void TDEvasion(const FString& Mode = TEXT("normal"));

	/** Overrides the secret boss: always replaces a boss of a wave, never, or normal (chance from DA_GameRules). */
	UFUNCTION(Exec)
	void TDSecretBoss(const FString& Mode = TEXT("normal"));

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

	/** Sets any game speed multiplier, for example 5 to fast-forward a test. */
	UFUNCTION(Exec)
	void TDSetGameSpeed(float GameSpeed);

	/** Opens every level (marks them won without stars). */
	UFUNCTION(Exec)
	void TDUnlockAll();

	/** Forgets all progress: only the first level stays open. */
	UFUNCTION(Exec)
	void TDResetProgress();

	/** Sets the stars of a level; LevelName is the end of its data asset name (Medieval_2). 0 = not won. */
	UFUNCTION(Exec)
	void TDSetStars(const FString& LevelName, int32 Stars);

	/** Shows every level with its state (locked, open, stars) on screen and in the log. */
	UFUNCTION(Exec)
	void TDShowProgress();

	/** Shows the player's own level slots on screen and in the log. */
	UFUNCTION(Exec)
	void TDCustomShow();

	/**
	 * Puts a test level into a slot: era EraIndex (0 = first), a straight road across the middle of the grid,
	 * the headquarters at its end and the waves of the era's first level.
	 */
	UFUNCTION(Exec)
	void TDCustomCreateTest(int32 Slot = 0, int32 EraIndex = 0);

	/** Opens the level of a slot in the level editor. */
	UFUNCTION(Exec)
	void TDCustomEdit(int32 Slot = 0);

	/** Changes the board size of a slot's level (cells outside are removed) and shows the slots. */
	UFUNCTION(Exec)
	void TDCustomResize(int32 Slot, int32 SizeX, int32 SizeY);

	/** Shows the decoration set of a slot's era and the decorations placed on its level. */
	UFUNCTION(Exec)
	void TDCustomProps(int32 Slot = 0);

	/** Sets the starting gold and lives of a slot's level (no limits) and shows the slots. */
	UFUNCTION(Exec)
	void TDCustomSetStats(int32 Slot, int32 Gold, int32 Lives);

	/** Shows the waves of a slot's level: per group the enemy, count, interval, start delay and road. */
	UFUNCTION(Exec)
	void TDCustomWaves(int32 Slot = 0);

	/** Plays the level of a slot on the custom level map. */
	UFUNCTION(Exec)
	void TDCustomPlay(int32 Slot = 0);

	/** Empties a level slot. */
	UFUNCTION(Exec)
	void TDCustomDelete(int32 Slot = 0);

	/** Toggles free building: towers cost nothing. */
	UFUNCTION(Exec)
	void TDFreeBuild();

	/** Toggles drawing of all enemy paths. */
	UFUNCTION(Exec)
	void TDShowPaths();

	/** Deals damage to every enemy. DamageType is the end of a Damage.* tag: Physical, Magic, Fire. */
	UFUNCTION(Exec)
	void TDDamageAllEnemies(float Amount, const FString& DamageType = TEXT("Physical"));

	/**
	 * Applies a status effect from DebugStatusEffects to every enemy.
	 * StatusName is the end of its Status.* tag: Slowed, Burning.
	 */
	UFUNCTION(Exec)
	void TDApplyStatus(const FString& StatusName);

	/** Toggles health numbers (with shield, evasion chance, statuses and the next drone release) above enemies. */
	UFUNCTION(Exec)
	void TDShowEnemyHealth();

	/** Toggles tower range circles, lines to targets, the beam multiplier and enemies hit by railgun, tesla and fields. */
	UFUNCTION(Exec)
	void TDShowTowerRanges();

	/** Toggles the build grid: green free, cyan free water, red blocked, blue occupied. */
	UFUNCTION(Exec)
	void TDShowGrid();

	/**
	 * Plays an effect of DebugEffects on the ground in the middle of the screen.
	 * EffectName is the end of the asset name (Hit for NS_Hit). Scale enlarges it like a bigger splash or enemy.
	 */
	UFUNCTION(Exec)
	void TDPlayEffect(const FString& EffectName, float Scale = 1.0f);

	/** Plays a sound of DebugSounds. SoundName is the end of the asset name (Archers_Fire for S_Tower_Archers_Fire). */
	UFUNCTION(Exec)
	void TDPlaySound(const FString& SoundName);

	/** Shows the level's tutorial again from the first hint. */
	UFUNCTION(Exec)
	void TDResetTutorial();

	/** Ends the running tutorial as if finished. */
	UFUNCTION(Exec)
	void TDSkipTutorial();

	/** Shows tutorial hint number Step (1 = first). */
	UFUNCTION(Exec)
	void TDTutorialStep(int32 Step);

	/** Gives the level the mood of era EraIndex (0 = first) to compare the eras' looks. */
	UFUNCTION(Exec)
	void TDEraLook(int32 EraIndex);

	/** Stops the music or starts it again. */
	UFUNCTION(Exec)
	void TDToggleMusic();

private:
	void SpawnNextEnemy();

	/** Enemy of DebugEnemies by name (see TDSpawnEnemies), logs the known names if there is none. */
	UTDEnemyData* FindDebugEnemy(const FString& EnemyName) const;

	void DrawEnemyHealth();

	void DrawTowerRanges();

	void DrawGrid();

protected:
	/** Effects TDApplyStatus can apply, found by the end of their Status.* tag. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TArray<FTDStatusEffectSpec> DebugStatusEffects;

	/** Sounds TDPlaySound can play. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TArray<TObjectPtr<USoundBase>> DebugSounds;

	/** Effects TDPlayEffect can play. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TArray<TObjectPtr<UNiagaraSystem>> DebugEffects;

	/** Enemy types TDSpawnEnemies can spawn. The first one is used when no name is given. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TArray<TObjectPtr<UTDEnemyData>> DebugEnemies;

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

	/** Enemies TDSpawnEnemies still has to spawn, in order. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UTDEnemyData>> SpawnQueue;

	bool bShowPaths = false;
};
