#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Towers/TDTargetingMode.h"
#include "TDDebugHUDWidget.generated.h"

class ATDGameState;
class UButton;
class UPanelWidget;
class UTDBuildButtonWidget;
class UTextBlock;
enum class ETDMatchResult : uint8;

/**
 * Temporary HUD for prototyping (lives, gold, waves, build menu, selected tower panel). Replaced by the real HUD in Stage 6.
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

	UFUNCTION()
	void HandleTargetingClicked();

	/** Shows the build menu, build confirm panel or tower panel depending on the controller state. */
	void UpdatePanelVisibility();

	UFUNCTION()
	void HandleWaveChanged(int32 CurrentWave, int32 TotalWaves);

	UFUNCTION()
	void HandleWaveCountdownChanged(int32 SecondsLeft);

	UFUNCTION()
	void HandleNextWaveClicked();

	/** Updates the countdown text and the next wave button (visibility, bonus). */
	void UpdateNextWave();

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	UFUNCTION()
	void HandleRestartClicked();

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

	/** Switches the selected tower's targeting mode. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TargetingButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TargetingLabel;

	/** {Mode} argument. Pick the ST_UI entry UI.Tower.Targeting. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText TargetingFormat;

	/** Name of each targeting mode. Pick the ST_UI entries UI.Targeting.*. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TMap<ETDTargetingMode, FText> TargetingModeNames;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WaveText;

	/** {Current} and {Total} arguments. Pick the ST_UI entry UI.HUD.Wave. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText WaveFormat;

	/** Holds the countdown and the next wave button. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> NextWavePanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountdownText;

	/** {Seconds} argument. Pick the ST_UI entry UI.Wave.Countdown. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText CountdownFormat;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NextWaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NextWaveLabel;

	/** Button label without a bonus (first wave). Pick the ST_UI entry UI.Wave.Call. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText NextWaveText;

	/** Button label with a {Gold} bonus. Pick the ST_UI entry UI.Wave.CallWithBonus. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText NextWaveWithBonusFormat;

	/** End screen over the whole HUD; hidden while the level is played. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> EndPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestartButton;

	/** Pick the ST_UI entry UI.Result.Victory. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText VictoryText;

	/** Pick the ST_UI entry UI.Result.Defeat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DefeatText;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
