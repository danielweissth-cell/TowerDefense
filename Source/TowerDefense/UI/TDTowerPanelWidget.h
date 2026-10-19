#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Towers/TDTargetingMode.h"
#include "TDTowerPanelWidget.generated.h"

class ATDGameState;
class UButton;
class UImage;
class UTextBlock;
enum class ETDMatchResult : uint8;

/** Panel of the selected tower: name and level, targeting mode, upgrade and sell. Hidden when nothing is selected. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDTowerPanelWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void Refresh();

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	UFUNCTION()
	void HandleTargetingClicked();

	UFUNCTION()
	void HandleUpgradeClicked();

	UFUNCTION()
	void HandleSellClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> TowerIcon;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	/** Damage bonus this tower gives (support) or gets (from a support tower nearby); hidden when there is none. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> BonusText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TargetingButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TargetingLabel;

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
	FText TitleFormat;

	/** Damage a support tower gives, {Bonus} argument (percent). Pick the ST_UI entry UI.Tower.AuraBonus. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText AuraBonusFormat;

	/** Range a support tower gives, {Bonus} argument (percent). Pick the ST_UI entry UI.Tower.AuraRangeBonus. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText AuraRangeBonusFormat;

	/** Damage got from a support tower: {Source} (its name) and {Bonus}. Pick the ST_UI entry UI.Tower.ReceivedBonus. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText ReceivedBonusFormat;

	/** Range got from a support tower: {Source} and {Bonus}. Pick the ST_UI entry UI.Tower.ReceivedRangeBonus. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText ReceivedRangeBonusFormat;

	/** {Mode} argument. Pick the ST_UI entry UI.Tower.Targeting. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText TargetingFormat;

	/** Name of each targeting mode. Pick the ST_UI entries UI.Targeting.*. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TMap<ETDTargetingMode, FText> TargetingModeNames;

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
