#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDMenuPlayerController.generated.h"

class UTDLevelData;

/** Player controller of the main menu: forwards menu commands to ATDMenuGameMode. */
UCLASS()
class TOWERDEFENSE_API ATDMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDMenuPlayerController();

	/** Opens a level chosen on the level select screen. */
	UFUNCTION(BlueprintCallable, Category = "TD|Menu")
	void StartLevel(UTDLevelData* Level);
};
