#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorSettingsWidget.generated.h"

class UButton;
class UEditableTextBox;
class UPanelWidget;
class UTDLevelEditorSizeButtonWidget;
class UTDLevelEditorSubsystem;
class UTextBlock;

/**
 * Level settings window of the level editor: name, starting gold and lives, board size (asks first when a smaller board
 * would remove something). Blocks taps on the board while open.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorSettingsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:
	UFUNCTION()
	void Refresh();

	UFUNCTION()
	void HandleNameCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	UFUNCTION()
	void HandleGoldMinusClicked();

	UFUNCTION()
	void HandleGoldPlusClicked();

	UFUNCTION()
	void HandleLivesMinusClicked();

	UFUNCTION()
	void HandleLivesPlusClicked();

	UFUNCTION()
	void HandleConfirmYesClicked();

	UFUNCTION()
	void HandleConfirmNoClicked();

	UFUNCTION()
	void HandleCloseClicked();

	/** Resizes at once, or asks first when something would be removed. */
	void HandleSizeClicked(FIntPoint Size);

	void CreateSizeButtons();

	UTDLevelEditorSubsystem* GetEditor() const;

protected:
	/** Hint text shown while empty: pick the ST_UI entry UI.Editor.NameHint in the designer. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> NameBox;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> GoldMinusButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> GoldPlusButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LivesText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> LivesMinusButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> LivesPlusButton;

	/** Gets a SizeButtonClass button per board size of Project Settings. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> SizeList;

	/** Shown over the window while a smaller board waits for confirmation. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> ConfirmPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ConfirmText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmYesButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmNoButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorSizeButtonWidget> SizeButtonClass;

	/** Question with a {Count} argument. Pick the ST_UI entry UI.Editor.ResizeWarning. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText ResizeWarningFormat;

private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UTDLevelEditorSizeButtonWidget>> SizeButtons;

	/** Board size waiting for the player's confirmation. */
	FIntPoint PendingSize = FIntPoint::ZeroValue;
};
