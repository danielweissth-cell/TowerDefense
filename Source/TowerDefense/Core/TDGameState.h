#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TDGameState.generated.h"

/** Holds the level's shared state (lives, gold, wave) and broadcasts changes to UI and other systems. */
UCLASS()
class TOWERDEFENSE_API ATDGameState : public AGameStateBase
{
	GENERATED_BODY()
};
