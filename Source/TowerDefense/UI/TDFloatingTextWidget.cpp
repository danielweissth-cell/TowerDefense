#include "UI/TDFloatingTextWidget.h"

#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"

void UTDFloatingTextWidget::Show(const FText& InText, const FVector& InWorldLocation)
{
	Text->SetText(InText);
	WorldLocation = InWorldLocation;
	Age = 0.0f;
	SetRenderOpacity(1.0f);
	SetVisibility(ESlateVisibility::HitTestInvisible);
	UpdatePosition();
}

void UTDFloatingTextWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// The bottom middle of the text sits on the world point.
	SetAlignmentInViewport(FVector2D(0.5f, 1.0f));
}

void UTDFloatingTextWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	Age += InDeltaTime;
	if (Age >= Lifetime)
	{
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	// Stays solid for most of its life, then fades quickly.
	const float LifeFraction = Age / Lifetime;
	SetRenderOpacity(1.0f - LifeFraction * LifeFraction);
	UpdatePosition();
}

void UTDFloatingTextWidget::UpdatePosition()
{
	const APlayerController* PlayerController = GetOwningPlayer();
	FVector2D ScreenPosition;
	const FVector Location = WorldLocation + FVector(0.0f, 0.0f, RiseHeight * Age / Lifetime);
	if (PlayerController && PlayerController->ProjectWorldLocationToScreen(Location, ScreenPosition, true))
	{
		SetPositionInViewport(ScreenPosition, true);
	}
}
