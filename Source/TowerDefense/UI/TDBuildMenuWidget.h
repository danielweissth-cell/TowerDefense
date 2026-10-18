#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDBuildMenuWidget.generated.h"

class ATDGameState;
class UButton;
class UPanelWidget;
class UTDBuildButtonWidget;
enum class ETDMatchResult : uint8;

/**
 * Build menu: one button per tower of the level, and in build mode the confirm / cancel buttons.
 * Hidden while a tower is selected or after the match ends.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDBuildMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	void CreateTowerButtons();

	UFUNCTION()
	void HandleStateChanged();

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	UFUNCTION()
	void HandleConfirmClicked();

	UFUNCTION()
	void HandleCancelClicked();

protected:
	/** Holds the tower buttons; hidden in build mode. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> TowerList;

	/** Holds the confirm and cancel buttons; shown in build mode. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> ConfirmPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CancelButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDBuildButtonWidget> BuildButtonClass;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
