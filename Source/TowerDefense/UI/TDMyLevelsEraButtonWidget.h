#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMyLevelsEraButtonWidget.generated.h"

class UButton;
class UTDEraData;
class UTextBlock;

DECLARE_DELEGATE_OneParam(FTDOnEraClicked, UTDEraData* /*Era*/);

/** Button with an era's name on the My Levels screen: picks the era of a new level. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDMyLevelsEraButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetEra(UTDEraData* InEra);

	FTDOnEraClicked OnEraClicked;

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

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDEraData> Era;
};
