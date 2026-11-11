#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDAnnouncementWidget.generated.h"

class UTextBlock;

/** Big text over the battle for a few seconds ("FAT IS COMING"); fades out and removes itself. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDAnnouncementWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Show(const FText& InText);

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text;

	/** Seconds on screen (real time, not affected by game speed). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0.5"))
	float Lifetime = 3.0f;

	/** Last seconds of the Lifetime spent fading out. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0"))
	float FadeDuration = 0.6f;

private:
	float Age = 0.0f;
};
