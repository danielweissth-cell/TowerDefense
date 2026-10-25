#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMyLevelsWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDEraData;
class UTDLevelEditorSizeButtonWidget;
class UTDMyLevelSlotWidget;
class UTDMyLevelsEraButtonWidget;

/**
 * My Levels screen of the main menu: the save slots of the player's own levels. Creating a level asks its era, then its
 * board size, and opens the editor; deleting asks first.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDMyLevelsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	void Refresh();

	void HandleCreateClicked(int32 Slot);

	void HandleDeleteClicked(int32 Slot);

	void HandleEraClicked(UTDEraData* Era);

	void HandleSizeClicked(FIntPoint Size);

	UFUNCTION()
	void HandleCreateBackClicked();

	UFUNCTION()
	void HandleConfirmYesClicked();

	UFUNCTION()
	void HandleConfirmNoClicked();

	UFUNCTION()
	void HandleBackClicked();

	/** Shows one step of creating a level, or none (bShowEras / bShowSizes both false). */
	void ShowCreateStep(bool bShowEras, bool bShowSizes);

protected:
	/** Gets a SlotClass row per save slot. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> SlotList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackButton;

	/** Window over the slots while a new level is being set up. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> CreatePanel;

	/** Era step: holds EraList and its title. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> EraPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> EraList;

	/** Board size step: holds SizeList and its title. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> SizePanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> SizeList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CreateBackButton;

	/** Asks before a level is deleted. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> ConfirmPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmYesButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmNoButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDMyLevelSlotWidget> SlotClass;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDMyLevelsEraButtonWidget> EraButtonClass;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorSizeButtonWidget> SizeButtonClass;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDEraData> PendingEra;

	/** Slot being created or waiting for the delete confirmation. */
	int32 PendingSlot = INDEX_NONE;

	FDelegateHandle LevelsChangedHandle;
};
