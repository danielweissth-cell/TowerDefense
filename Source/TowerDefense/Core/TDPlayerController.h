#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;

/** Player input entry point: registers the gameplay input context. Tower selection and building come later. */
UCLASS()
class TOWERDEFENSE_API ATDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDPlayerController();

protected:
	virtual void BeginPlay() override;

	/** Input context with touch, mouse and camera bindings. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Input")
	TObjectPtr<UInputMappingContext> GameplayMappingContext;

	/** Temporary text HUD for prototyping. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> DebugHUDWidgetClass;

private:
	void CreateDebugHUD();

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> DebugHUDWidget;
};
