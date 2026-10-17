#include "UI/TDDebugMenuButtonWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UTDDebugMenuButtonWidget::SetLabel(const FString& InLabel)
{
	// Developer-only text, not localized (DECISIONS #67).
	Label->SetText(FText::AsCultureInvariant(InLabel));
}

void UTDDebugMenuButtonWidget::SetSelected(bool bSelected)
{
	Button->SetBackgroundColor(bSelected ? SelectedColor : NormalColor);
}

void UTDDebugMenuButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDDebugMenuButtonWidget::HandleClicked()
{
	OnButtonClicked.Broadcast(this);
}
