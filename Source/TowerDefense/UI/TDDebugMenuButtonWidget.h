#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDDebugMenuButtonWidget.generated.h"

class UButton;
class UTDDebugMenuButtonWidget;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnDebugMenuButtonClicked, UTDDebugMenuButtonWidget*, ClickedButton);

/** Button of the debug menu (tab or command). The menu decides what a click does. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDDebugMenuButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetLabel(const FString& InLabel);

	/** Highlights the button (the open tab). */
	void SetSelected(bool bSelected);

	UPROPERTY(BlueprintAssignable, Category = "TD|Debug")
	FTDOnDebugMenuButtonClicked OnButtonClicked;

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

	/** Button tint of the open tab. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	FLinearColor SelectedColor = FLinearColor(1.0f, 0.75f, 0.2f);

	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	FLinearColor NormalColor = FLinearColor::White;
};
