#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelButtonWidget.generated.h"

class UButton;
class UTDLevelData;
class UTDStarsWidget;
class UTextBlock;

/** One level on the level select screen: number and name, best stars, or a lock while it is closed. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetLevel(UTDLevelData* InLevel, int32 Number, int32 Stars, bool bUnlocked);

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTDStarsWidget> Stars;

	/** Shown instead of the stars while the level is closed. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LockedText;

	/** {Number} and {Name} arguments. Pick the ST_UI entry UI.LevelSelect.LevelTitle. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText TitleFormat;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDLevelData> Level;
};
