#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMainMenuWidget.generated.h"

class UButton;
class UTDMyLevelsWidget;

/**
 * Main menu screen: Play (opens level select), My Levels (once every campaign level is won) and Settings.
 * No Quit button: iOS apps must not quit themselves.
 */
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

	UFUNCTION()
	void HandleMyLevelsClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PlayButton;

	/** Disabled until every campaign level is won. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> MyLevelsButton;

	/** Says when My Levels opens; shown while it is locked. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> MyLevelsLockedText;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDMyLevelsWidget> MyLevelsClass;
};
