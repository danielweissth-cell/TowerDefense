#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDFloatingTextWidget.generated.h"

class UTextBlock;

/**
 * Short text that rises from a point in the world and fades out ("+10" over a killed enemy).
 * Reused by ATDHUD: hidden (collapsed) when finished, shown again with Show.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDFloatingTextWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Starts the text at WorldLocation. */
	void Show(const FText& InText, const FVector& InWorldLocation);

	bool IsShowing() const { return GetVisibility() != ESlateVisibility::Collapsed; }

protected:
	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	/** Places the text over its world point, raised by the part of its life already passed. */
	void UpdatePosition();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text;

	/** Seconds from appearing to disappearing (real time, not affected by game speed). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0.1"))
	float Lifetime = 1.0f;

	/** How high the text rises over its life, cm in the world. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "0"))
	float RiseHeight = 100.0f;

private:
	FVector WorldLocation = FVector::ZeroVector;

	float Age = 0.0f;
};
