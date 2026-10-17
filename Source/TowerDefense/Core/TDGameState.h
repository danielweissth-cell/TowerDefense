#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TDGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnLivesChanged, int32, Lives);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnGoldChanged, int32, Gold);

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

private:
	int32 Lives = 0;

	int32 Gold = 0;
};
