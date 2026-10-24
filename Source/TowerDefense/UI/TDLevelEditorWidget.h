#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "TDLevelEditorWidget.generated.h"

class UButton;
class UTextBlock;
class UTDLevelEditorSubsystem;

/** Tool panel of the level editor: road and headquarters tools, save, test play, exit, and a status line. */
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
	void HandleSaveClicked();

	UFUNCTION()
	void HandleTestClicked();

	UFUNCTION()
	void HandleExitClicked();

	UTDLevelEditorSubsystem* GetEditor() const;

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> FirstRoadButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SecondRoadButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> HeadquartersButton;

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

	/** Shown when the level has no problems. Pick the ST_UI entry UI.Editor.Ready. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText ReadyText;
};
