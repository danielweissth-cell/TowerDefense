#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDTutorialHintWidget.generated.h"

class UButton;
class UTDTutorialSubsystem;
class UTextBlock;

/** Shows the current tutorial hint (UTDTutorialSubsystem) with Next and Skip buttons; hidden when none runs. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDTutorialHintWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	virtual void NativeDestruct() override;

private:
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

	/** Next button text. Pick the ST_Tutorial entry Tutorial.Next. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText NextText;

	/** Next button text on the last step. Pick the ST_Tutorial entry Tutorial.Done. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DoneText;

private:
	TWeakObjectPtr<UTDTutorialSubsystem> Tutorial;
};
