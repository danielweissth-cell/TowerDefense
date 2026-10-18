#include "UI/TDLevelButtonWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/TDMenuPlayerController.h"
#include "Data/TDLevelData.h"
#include "UI/TDStarsWidget.h"

void UTDLevelButtonWidget::SetLevel(UTDLevelData* InLevel, int32 Number, int32 InStars, bool bUnlocked)
{
	Level = InLevel;
	if (!IsValid(Level))
	{
		return;
	}

	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Number"), FText::AsNumber(Number));
	Arguments.Add(TEXT("Name"), Level->DisplayName);
	TitleText->SetText(FText::Format(TitleFormat, Arguments));

	Button->SetIsEnabled(bUnlocked);
	Stars->SetStars(InStars);
	Stars->SetVisibility(bUnlocked ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	LockedText->SetVisibility(bUnlocked ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}

void UTDLevelButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDLevelButtonWidget::HandleClicked()
{
	if (ATDMenuPlayerController* PlayerController = GetOwningPlayer<ATDMenuPlayerController>())
	{
		PlayerController->StartLevel(Level);
	}
}
