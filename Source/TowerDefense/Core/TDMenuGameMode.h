#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDMenuGameMode.generated.h"

class UWorld;

/** Game mode of the main menu map: no pawn, menu UI only (set in BP_TDMenuGameMode). */
UCLASS()
class TOWERDEFENSE_API ATDMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDMenuGameMode();

	/** Opens the level the Play button starts. */
	void StartGame();

protected:
	virtual void BeginPlay() override;

protected:
	/** Level started by Play. Replaced by level selection in Stage 7. Add it to Project Settings > Maps to Cook. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Menu")
	TSoftObjectPtr<UWorld> PlayLevel;
};
