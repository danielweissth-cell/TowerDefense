#include "UI/TDLevelEditorSizeButtonWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UTDLevelEditorSizeButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDLevelEditorSizeButtonWidget::SetSize(const FIntPoint& InSize)
{
	Size = InSize;
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Width"), FText::AsNumber(Size.X));
	Arguments.Add(TEXT("Height"), FText::AsNumber(Size.Y));
	Label->SetText(FText::Format(SizeFormat, Arguments));
}

void UTDLevelEditorSizeButtonWidget::SetSelected(bool bSelected)
{
	Button->SetIsEnabled(!bSelected);
}

void UTDLevelEditorSizeButtonWidget::HandleClicked()
{
	OnSizeClicked.ExecuteIfBound(Size);
}
