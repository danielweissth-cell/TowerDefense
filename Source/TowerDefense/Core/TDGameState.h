#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TDGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnLivesChanged, int32, Lives);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnGoldChanged, int32, Gold);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTDOnGoldRewarded, int32, Amount, FVector, WorldLocation);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTDOnWaveChanged, int32, CurrentWave, int32, TotalWaves);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnWaveCountdownChanged, int32, SecondsLeft);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnGameSpeedChanged, float, GameSpeed);

/** How the level ended. None while it is being played. */
UENUM(BlueprintType)
enum class ETDMatchResult : uint8
{
	None,
	Victory,
	Defeat
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnMatchEnded, ETDMatchResult, Result);

/** Holds the level's shared state (lives, gold, wave) and broadcasts changes to UI and other systems. */
UCLASS()
class TOWERDEFENSE_API ATDGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "TD|Lives")
	int32 GetLives() const { return Lives; }

	/** Sets lives (never below zero) and broadcasts OnLivesChanged if the value changed. */
	void SetLives(int32 NewLives);

	UPROPERTY(BlueprintAssignable, Category = "TD|Lives")
	FTDOnLivesChanged OnLivesChanged;

	UFUNCTION(BlueprintPure, Category = "TD|Gold")
	int32 GetGold() const { return Gold; }

	/** Sets gold (never below zero) and broadcasts OnGoldChanged if the value changed. */
	void SetGold(int32 NewGold);

	UPROPERTY(BlueprintAssignable, Category = "TD|Gold")
	FTDOnGoldChanged OnGoldChanged;

	/** Adds gold earned at a place in the world (a killed enemy) and broadcasts OnGoldRewarded. */
	void RewardGold(int32 Amount, const FVector& WorldLocation);

	/** For the floating "+N" over the place the gold came from. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Gold")
	FTDOnGoldRewarded OnGoldRewarded;

	/** Number of the current wave (1-based), 0 before the first one. */
	UFUNCTION(BlueprintPure, Category = "TD|Wave")
	int32 GetCurrentWave() const { return CurrentWave; }

	UFUNCTION(BlueprintPure, Category = "TD|Wave")
	int32 GetTotalWaves() const { return TotalWaves; }

	void SetWave(int32 NewCurrentWave, int32 NewTotalWaves);

	UPROPERTY(BlueprintAssignable, Category = "TD|Wave")
	FTDOnWaveChanged OnWaveChanged;

	/** Whole seconds until the next wave starts by itself, -1 when no countdown is running. */
	UFUNCTION(BlueprintPure, Category = "TD|Wave")
	int32 GetSecondsUntilNextWave() const { return SecondsUntilNextWave; }

	void SetSecondsUntilNextWave(int32 Seconds);

	UPROPERTY(BlueprintAssignable, Category = "TD|Wave")
	FTDOnWaveCountdownChanged OnWaveCountdownChanged;

	/** Current game speed multiplier (1 = normal). */
	UFUNCTION(BlueprintPure, Category = "TD|Speed")
	float GetGameSpeed() const { return GameSpeed; }

	void SetGameSpeed(float NewGameSpeed);

	UPROPERTY(BlueprintAssignable, Category = "TD|Speed")
	FTDOnGameSpeedChanged OnGameSpeedChanged;

	UFUNCTION(BlueprintPure, Category = "TD|Match")
	ETDMatchResult GetMatchResult() const { return MatchResult; }

	bool IsMatchOver() const { return MatchResult != ETDMatchResult::None; }

	/** Records the result once and broadcasts OnMatchEnded. Later calls are ignored. Stars: 1-3 on victory, else 0. */
	void SetMatchResult(ETDMatchResult Result, int32 Stars = 0);

	/** Stars earned on this level (DECISIONS #77), 0 until a victory. */
	UFUNCTION(BlueprintPure, Category = "TD|Match")
	int32 GetStarsEarned() const { return StarsEarned; }

	UPROPERTY(BlueprintAssignable, Category = "TD|Match")
	FTDOnMatchEnded OnMatchEnded;

private:
	int32 Lives = 0;

	int32 Gold = 0;

	int32 CurrentWave = 0;

	int32 TotalWaves = 0;

	int32 SecondsUntilNextWave = -1;

	float GameSpeed = 1.0f;

	ETDMatchResult MatchResult = ETDMatchResult::None;

	int32 StarsEarned = 0;
};
