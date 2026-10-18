#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMainMenuWidget.generated.h"

class UButton;

/** Main menu screen: Play (opens level select) and Settings. No Quit button: iOS apps must not quit themselves. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleSettingsClicked();

	UFUNCTION()
	void HandlePlayClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PlayButton;
};
