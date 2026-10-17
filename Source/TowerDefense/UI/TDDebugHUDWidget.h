#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDDebugHUDWidget.generated.h"

class ATDGameState;
class UButton;
class UPanelWidget;
class UTDBuildButtonWidget;
class UTextBlock;

/**
 * Temporary HUD for prototyping (lives, gold, build menu, selected tower panel). Replaced by the real HUD in Stage 6.
 * Only displays events and forwards button presses to ATDPlayerController; holds no game logic.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDDebugHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HandleLivesChanged(int32 Lives);

	UFUNCTION()
	void HandleGoldChanged(int32 Gold);

	/** Creates one build button per tower available on the level. */
	void CreateBuildButtons();

	UFUNCTION()
	void HandleBuildStateChanged();

	UFUNCTION()
	void HandleConfirmBuildClicked();

	UFUNCTION()
	void HandleCancelBuildClicked();

	UFUNCTION()
	void HandleTowerSelectionChanged();

	UFUNCTION()
	void HandleUpgradeClicked();

	UFUNCTION()
	void HandleSellClicked();

	/** Shows the build menu, build confirm panel or tower panel depending on the controller state. */
	void UpdatePanelVisibility();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LivesText;

	/** Lives label with a {Lives} argument. Pick the ST_UI entry UI.HUD.Lives. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText LivesFormat;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	/** Gold label with a {Gold} argument. Pick the ST_UI entry UI.HUD.Gold. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText GoldFormat;

	/** Holds the build buttons; hidden in build mode. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> BuildMenuPanel;

	/** Holds the confirm and cancel buttons; shown in build mode. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> BuildConfirmPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmBuildButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CancelBuildButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDBuildButtonWidget> BuildButtonClass;

	/** Holds the selected tower's info and buttons; shown while a tower is selected. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> TowerPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerTitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> UpgradeButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UpgradeLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SellButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SellLabel;

	/** {Name} and {Level} arguments. Pick the ST_UI entry UI.Tower.Title. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText TowerTitleFormat;

	/** {Cost} argument. Pick the ST_UI entry UI.Tower.Upgrade. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText UpgradeFormat;

	/** Shown on the upgrade button at the last level. Pick the ST_UI entry UI.Tower.MaxLevel. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText MaxLevelText;

	/** {Gold} argument. Pick the ST_UI entry UI.Tower.Sell. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText SellFormat;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
