#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDMenuGameMode.generated.h"

class UTDLevelData;

/** Game mode of the main menu map: no pawn, menu UI only (set in BP_TDMenuGameMode). Starts the chosen level. */
UCLASS()
class TOWERDEFENSE_API ATDMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDMenuGameMode();

	/** Opens the map of a level if the player has unlocked it. */
	void StartLevel(const UTDLevelData* Level);

protected:
	virtual void BeginPlay() override;
};
