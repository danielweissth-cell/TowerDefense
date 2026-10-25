#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDPauseMenuWidget.generated.h"

class UButton;

/** Pause menu opened by ATDHUD: resume, restart the level, settings or go to the main menu. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDPauseMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleSettingsClicked();

	UFUNCTION()
	void HandleResumeClicked();

	UFUNCTION()
	void HandleRestartClicked();

	UFUNCTION()
	void HandleMainMenuClicked();

	UFUNCTION()
	void HandleBackToEditorClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ResumeButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> MainMenuButton;

	/** Holds BackToEditorButton; shown only for a test play started by the level editor. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> BackToEditorPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackToEditorButton;
};
