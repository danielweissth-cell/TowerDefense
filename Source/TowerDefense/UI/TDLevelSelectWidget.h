#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelSelectWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDLevelButtonWidget;
class UTextBlock;

/** Level select: one era at a time (arrows switch eras) with a button per level. Opened by Play in the main menu. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelSelectWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

private:
	/** Fills the screen with the era at EraIndex. */
	void ShowEra(int32 NewEraIndex);

	UFUNCTION()
	void HandlePreviousEraClicked();

	UFUNCTION()
	void HandleNextEraClicked();

	UFUNCTION()
	void HandleBackClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> EraText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PreviousEraButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NextEraButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> LevelList;

	/** Shown instead of the levels for an era that has none yet. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ComingSoonText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelButtonWidget> LevelButtonClass;

private:
	int32 EraIndex = 0;
};
