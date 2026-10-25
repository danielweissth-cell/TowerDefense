#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "TDLevelEditorWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDLevelEditorPropButtonWidget;
class UTextBlock;
class UTDLevelEditorSubsystem;

/** Tool panel of the level editor: road, headquarters, decoration and eraser tools, save, test play, exit, a status line. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void Refresh();

	UFUNCTION()
	void HandleFirstRoadClicked();

	UFUNCTION()
	void HandleSecondRoadClicked();

	UFUNCTION()
	void HandleHeadquartersClicked();

	UFUNCTION()
	void HandleEraserClicked();

	UFUNCTION()
	void HandleSettingsClicked();

	UFUNCTION()
	void HandleWavesClicked();

	UFUNCTION()
	void HandleSaveClicked();

	UFUNCTION()
	void HandleTestClicked();

	UFUNCTION()
	void HandleExitClicked();

	UTDLevelEditorSubsystem* GetEditor() const;

	/** Fills the palette with a button per decoration of the era's set. */
	void CreatePropButtons();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> FirstRoadButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SecondRoadButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> HeadquartersButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> EraserButton;

	/** Palette: gets a PropButtonClass button per decoration (put it in a scroll box for big sets). */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> PropList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SettingsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> WavesButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TestButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ExitButton;

	/** The hint of the last tap, else the first problem of the level, else ReadyText. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> StatusText;

	/** Text of every Editor.Hint.* and Editor.Problem.* tag. Pick the ST_UI entries UI.Editor.*. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (Categories = "Editor"))
	TMap<FGameplayTag, FText> MessageTexts;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorPropButtonWidget> PropButtonClass;

	/** Level settings window (name, gold, lives, board size). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> SettingsClass;

	/** Waves window. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> WavesClass;

	/** Shown when the level has no problems. Pick the ST_UI entry UI.Editor.Ready. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText ReadyText;

private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UTDLevelEditorPropButtonWidget>> PropButtons;
};
