#include "UI/TDTutorialHintWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/TDTutorialData.h"
#include "Engine/World.h"
#include "Systems/TDTutorialSubsystem.h"

void UTDTutorialHintWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NextButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNextClicked);
	SkipButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSkipClicked);

	Tutorial = GetWorld() ? GetWorld()->GetSubsystem<UTDTutorialSubsystem>() : nullptr;
	if (Tutorial.IsValid())
	{
		Tutorial->OnTutorialChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
	}
	Refresh();
}

void UTDTutorialHintWidget::NativeDestruct()
{
	if (Tutorial.IsValid())
	{
		Tutorial->OnTutorialChanged.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UTDTutorialHintWidget::Refresh()
{
	const FTDTutorialStep* Step = Tutorial.IsValid() ? Tutorial->GetCurrentStep() : nullptr;
	SetVisibility(Step ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	if (!Step)
	{
		return;
	}

	MessageText->SetText(Step->Message);
	NextButton->SetVisibility(Step->CompleteOn.IsValid() ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	NextLabel->SetText(Tutorial->IsLastStep() ? DoneText : NextText);
	// Skipping makes no sense on the last hint: Done closes it.
	SkipButton->SetVisibility(Tutorial->IsLastStep() ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

void UTDTutorialHintWidget::HandleNextClicked()
{
	if (Tutorial.IsValid())
	{
		Tutorial->ContinueStep();
	}
}

void UTDTutorialHintWidget::HandleSkipClicked()
{
	if (Tutorial.IsValid())
	{
		Tutorial->Skip();
	}
}
