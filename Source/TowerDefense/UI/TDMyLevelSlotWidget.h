#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMyLevelSlotWidget.generated.h"

class UButton;
class UTextBlock;

DECLARE_DELEGATE_OneParam(FTDOnSlotAction, int32 /*Slot*/);

/**
 * One save slot on the My Levels screen. A used slot shows the level (name, era, board, waves, "not ready") with Play,
 * Edit and Delete; an empty slot shows Create. Create and Delete go to the screen, which asks the details.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDMyLevelSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetSlot(int32 InSlot);

	FTDOnSlotAction OnCreateClicked;

	FTDOnSlotAction OnDeleteClicked;

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandlePlayClicked();

	UFUNCTION()
	void HandleEditClicked();

	UFUNCTION()
	void HandleDeleteClicked();

	UFUNCTION()
	void HandleCreateClicked();

protected:
	/** Shown for a used slot. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> LevelPanel;

	/** Shown for an empty slot. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> EmptyPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> InfoText;

	/** Shown while the level has problems and cannot be played. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> NotReadyText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PlayButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> EditButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DeleteButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CreateButton;

	/** Name of a level the player did not name, with a {Number} argument. Pick the ST_UI entry UI.MyLevels.DefaultName. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DefaultNameFormat;

	/** {Era}, {Width}, {Height} and {Waves} (plural forms). Pick the ST_UI entry UI.MyLevels.Info. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText InfoFormat;

private:
	int32 Slot = INDEX_NONE;
};
