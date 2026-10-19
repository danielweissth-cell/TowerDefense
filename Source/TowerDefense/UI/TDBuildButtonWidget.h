#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDBuildButtonWidget.generated.h"

class UButton;
class UImage;
class UTDTowerData;
class UTextBlock;

/** Build menu button for one tower type: shows its picture and cost, starts build mode on click. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDBuildButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetTower(UTDTowerData* InTowerData, int32 Cost);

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

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Label;

	/** Label with {Name} and {Cost} arguments. Pick the ST_UI entry UI.Build.TowerButton. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText LabelFormat;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDTowerData> TowerData;
};
