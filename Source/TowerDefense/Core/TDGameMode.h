#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDGameMode.generated.h"

class ATDEnemyBase;
class ATDTowerBase;
class UNiagaraSystem;
class UTDGameRulesData;
class UTDLevelData;
class UTDTowerData;
struct FTDDamageInfo;
enum class ETDMatchResult : uint8;

/** Level rules: start, victory, defeat. Wires up the project's controller, state and camera classes. */
DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnTowerEvent, ATDTowerBase* /*Tower*/);

UCLASS()
class TOWERDEFENSE_API ATDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDGameMode();

	virtual void InitGameState() override;

	/** Gold needed to build a tower of this type. */
	int32 GetBuildCost(const UTDTowerData* TowerData) const;

	/** True if the cell is free and the player can pay for the tower. */
	bool CanBuildTower(const UTDTowerData* TowerData, const FIntPoint& Cell) const;

	/** Pays for and places a tower on the cell. Returns nullptr if it cannot be built there. */
	ATDTowerBase* BuildTower(UTDTowerData* TowerData, const FIntPoint& Cell);

	/** Gold needed to upgrade the tower to its next level, or 0 if it is at the last level. */
	int32 GetUpgradeCost(const ATDTowerBase* Tower) const;

	/** True if the tower has a next level and the player can pay for it. */
	bool CanUpgradeTower(const ATDTowerBase* Tower) const;

	/** Pays for and applies the next level. Returns false if it cannot be upgraded. */
	bool UpgradeTower(ATDTowerBase* Tower);

	/** Gold the player gets back for selling the tower. */
	int32 GetSellValue(const ATDTowerBase* Tower) const;

	/** Removes the tower, frees its cell and returns part of the invested gold. */
	void SellTower(ATDTowerBase* Tower);

	/** True if the player may call the next wave now (between waves or before the first). */
	bool CanCallNextWave() const;

	/** Gold the player would get for calling the next wave right now (DECISIONS #60). */
	int32 GetEarlyWaveBonus() const;

	/** Starts the next wave now and pays the early call bonus. */
	void CallNextWave();

	/** Ends the level: stops the waves, pauses the world and records the result (DECISIONS #63). Only the first call counts. */
	void EndMatch(ETDMatchResult Result);

	/** Reloads the current level from scratch. */
	void RestartMatch();

	/** Leaves the level for the main menu. */
	void ReturnToMainMenu();

	/** The level after this one if the player may play it now (after a victory), else nullptr. */
	UTDLevelData* GetUnlockedNextLevel() const;

	/** Opens the next level (victory screen button). */
	void StartNextLevel();

	/** Switches to the next speed of GameRules->GameSpeeds (x1 -> x2 -> x3 -> x0.5 -> x1). Waves, enemies and timers follow it. */
	void CycleGameSpeed();

	/** Sets any speed multiplier (debug). Normal play uses CycleGameSpeed. */
	void SetGameSpeed(float GameSpeed);

	/** Broadcast after the player builds, upgrades or sells a tower (for sounds). */
	FTDOnTowerEvent OnTowerBuilt;
	FTDOnTowerEvent OnTowerUpgraded;
	FTDOnTowerEvent OnTowerSold;

	/** Debug: towers cost nothing. */
	void SetFreeBuild(bool bInFreeBuild) { bFreeBuild = bInFreeBuild; }

	bool IsFreeBuild() const { return bFreeBuild; }

	/** Economy, speeds and the fan-made content rules. */
	const UTDGameRulesData* GetGameRules() const { return GameRules; }

protected:
	virtual void BeginPlay() override;

protected:
	/** Main menu map. Set in BP_TDGameMode. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Rules")
	TSoftObjectPtr<UWorld> MainMenuLevel;

	/** Economy and other shared rules. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Rules")
	TObjectPtr<UTDGameRulesData> GameRules;

	/** Coins played where a killed enemy gives gold. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Visual")
	TObjectPtr<UNiagaraSystem> GoldRewardEffect;

private:
	/** Spends gold unless free build is on. Returns false if there is not enough. */
	bool TrySpendGold(int32 Amount);

	void HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy);

	void HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow);

	UFUNCTION()
	void HandleLivesChanged(int32 Lives);

	void HandleWaveStarted(int32 WaveIndex);

	void HandleWaveCountdownChanged(int32 SecondsLeft);

	void HandleAllWavesCompleted();

	bool bFreeBuild = false;

	/** Index into GameRules->GameSpeeds. */
	int32 GameSpeedIndex = 0;
};
