#include "UI/TDAnnouncementWidget.h"

#include "Components/TextBlock.h"

void UTDAnnouncementWidget::Show(const FText& InText)
{
	Text->SetText(InText);
	Age = 0.0f;
	SetRenderOpacity(1.0f);
}

void UTDAnnouncementWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	Age += InDeltaTime;
	if (Age >= Lifetime)
	{
		RemoveFromParent();
		return;
	}
	const float FadeStart = Lifetime - FadeDuration;
	SetRenderOpacity(Age <= FadeStart || FadeDuration <= 0.0f ? 1.0f : 1.0f - (Age - FadeStart) / FadeDuration);
}
