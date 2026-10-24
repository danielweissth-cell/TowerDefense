#include "UI/TDLevelEditorWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"
#include "Systems/TDLevelEditorSubsystem.h"

void UTDLevelEditorWidget::NativeConstruct()
{
	Super::NativeConstruct();

	FirstRoadButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleFirstRoadClicked);
	SecondRoadButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSecondRoadClicked);
	HeadquartersButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHeadquartersClicked);
	SaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSaveClicked);
	TestButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleTestClicked);
	ExitButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleExitClicked);
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
	}
	Refresh();
}

void UTDLevelEditorWidget::NativeDestruct()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.RemoveDynamic(this, &ThisClass::Refresh);
	}

	Super::NativeDestruct();
}

UTDLevelEditorSubsystem* UTDLevelEditorWidget::GetEditor() const
{
	return GetWorld() ? GetWorld()->GetSubsystem<UTDLevelEditorSubsystem>() : nullptr;
}

void UTDLevelEditorWidget::Refresh()
{
	const UTDLevelEditorSubsystem* Editor = GetEditor();
	if (!Editor || !Editor->IsActive())
	{
		return;
	}

	// The tool in use shows as the pressed (disabled) button.
	const bool bRoadTool = Editor->GetTool() == ETDLevelEditorTool::Road;
	FirstRoadButton->SetIsEnabled(!(bRoadTool && Editor->GetActiveRoad() == 0));
	SecondRoadButton->SetIsEnabled(!(bRoadTool && Editor->GetActiveRoad() == 1));
	HeadquartersButton->SetIsEnabled(Editor->GetTool() != ETDLevelEditorTool::Headquarters);

	const FGameplayTagContainer Problems = Editor->GetProblems();
	TestButton->SetIsEnabled(Problems.IsEmpty());
	SaveButton->SetIsEnabled(Editor->IsDirty());

	FText Status = ReadyText;
	if (Editor->GetLastHint().IsValid())
	{
		Status = MessageTexts.FindRef(Editor->GetLastHint());
	}
	else if (!Problems.IsEmpty())
	{
		Status = MessageTexts.FindRef(Problems.First());
	}
	StatusText->SetText(Status);
}

void UTDLevelEditorWidget::HandleFirstRoadClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->SetActiveRoad(0);
	}
}

void UTDLevelEditorWidget::HandleSecondRoadClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->SetActiveRoad(1);
	}
}

void UTDLevelEditorWidget::HandleHeadquartersClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->SetTool(ETDLevelEditorTool::Headquarters);
	}
}

void UTDLevelEditorWidget::HandleSaveClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->Save();
	}
}

void UTDLevelEditorWidget::HandleTestClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->TestPlay();
	}
}

void UTDLevelEditorWidget::HandleExitClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->Exit();
	}
}
