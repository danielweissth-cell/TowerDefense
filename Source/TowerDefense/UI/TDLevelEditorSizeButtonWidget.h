#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorSizeButtonWidget.generated.h"

class UButton;
class UTextBlock;

DECLARE_DELEGATE_OneParam(FTDOnBoardSizeClicked, FIntPoint /*Size*/);

/** Button of the level settings for one board size: shows "20 × 12", reports a click with its size. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorSizeButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetSize(const FIntPoint& InSize);

	const FIntPoint& GetSize() const { return Size; }

	/** The board's current size shows as the pressed (disabled) button. */
	void SetSelected(bool bSelected);

	FTDOnBoardSizeClicked OnSizeClicked;

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Label;

	/** Label with {Width} and {Height} arguments. Pick the ST_UI entry UI.Editor.BoardSizeFormat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText SizeFormat;

private:
	FIntPoint Size = FIntPoint::ZeroValue;
};
