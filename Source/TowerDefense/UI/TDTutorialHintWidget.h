#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameplayTagContainer.h"
#include "TDTutorialHintWidget.generated.h"

class UButton;
class UCanvasPanel;
class UImage;
class UTDTutorialSubsystem;
class UTextBlock;

/**
 * Shows the current tutorial hint (UTDTutorialSubsystem) with Next and Skip buttons, and a bobbing arrow over
 * what the step points at. Hidden when no tutorial runs.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDTutorialHintWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	virtual void NativeDestruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	/** Moves the arrow over the step's target; hides it when the target is not on screen. */
	void UpdatePointer();

	/** Where the arrow tip goes, in PointerLayer space. False if the target is not shown. */
	bool FindPointerTarget(FGameplayTag Pointer, FVector2D& OutLocal) const;

	/** A widget with this name in any of the player's widgets (the HUD), or nullptr. */
	UWidget* FindHudWidget(FName WidgetName) const;

	UFUNCTION()
	void Refresh();

	UFUNCTION()
	void HandleNextClicked();

	UFUNCTION()
	void HandleSkipClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> MessageText;

	/** Shown only on steps the player closes himself (no completing event). */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NextButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NextLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SkipButton;

	/** Full-screen layer the arrow moves on. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> PointerLayer;

	/** Its slot alignment must be (0.5, 1): the bottom middle is the tip. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> PointerArrow;

	/** HUD widget (by name) the arrow points at for each Tutorial.Pointer tag; Tutorial.Pointer.Tower needs none. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (Categories = "Tutorial.Pointer"))
	TMap<FGameplayTag, FName> PointerWidgetNames;

	/** How far the arrow bobs up, in UI units. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0"))
	float PointerBobHeight = 18.0f;

	/** Bobs per second. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0"))
	float PointerBobRate = 1.5f;

	/** Height above a tower's base the arrow points at, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0"))
	float TowerPointerHeight = 250.0f;

	/** Next button text. Pick the ST_Tutorial entry Tutorial.Next. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText NextText;

	/** Next button text on the last step. Pick the ST_Tutorial entry Tutorial.Done. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DoneText;

private:
	TWeakObjectPtr<UTDTutorialSubsystem> Tutorial;

	/** HUD widget of the current step, found once per step. */
	TWeakObjectPtr<UWidget> PointerWidget;

	float PointerTime = 0.0f;
};
