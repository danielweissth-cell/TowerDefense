#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDMenuPlayerController.generated.h"

/** Player controller of the main menu: forwards menu buttons to ATDMenuGameMode. */
UCLASS()
class TOWERDEFENSE_API ATDMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDMenuPlayerController();

	UFUNCTION(BlueprintCallable, Category = "TD|Menu")
	void StartGame();
};
