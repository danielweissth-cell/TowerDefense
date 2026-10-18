#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDStarsWidget.generated.h"

class UImage;

/** Three stars, the first N lit (DECISIONS #77). Used on level buttons and on the victory screen. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDStarsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetStars(int32 Stars);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Star1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Star2;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Star3;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FLinearColor EarnedColor = FLinearColor(1.0f, 0.8f, 0.1f);

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FLinearColor MissingColor = FLinearColor(0.2f, 0.2f, 0.2f, 0.8f);
};
