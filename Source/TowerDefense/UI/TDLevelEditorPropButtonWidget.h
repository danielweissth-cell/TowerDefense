#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorPropButtonWidget.generated.h"

class UButton;
class UImage;
class UTexture2D;

/** Palette button of the level editor for one decoration: shows its icon, selects it on click. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorPropButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetProp(const FName& InPropId, UTexture2D* IconTexture);

	const FName& GetPropId() const { return PropId; }

	/** The selected decoration shows as the pressed (disabled) button, like the tool buttons. */
	void SetSelected(bool bSelected);

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Icon;

private:
	FName PropId;
};
