#include "UI/TDLevelEditorWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Data/TDEraData.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Systems/TDLevelEditorSubsystem.h"
#include "UI/TDHUD.h"
#include "UI/TDLevelEditorPropButtonWidget.h"
#include "UI/TDUILayoutWidget.h"

void UTDLevelEditorWidget::NativeConstruct()
{
	Super::NativeConstruct();

	FirstRoadButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleFirstRoadClicked);
	SecondRoadButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSecondRoadClicked);
	HeadquartersButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHeadquartersClicked);
	EraserButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEraserClicked);
	SettingsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSettingsClicked);
	WavesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleWavesClicked);
	SaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSaveClicked);
	TestButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleTestClicked);
	ExitButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleExitClicked);
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
	}
	CreatePropButtons();
	Refresh();
}

void UTDLevelEditorWidget::CreatePropButtons()
{
	const UTDLevelEditorSubsystem* Editor = GetEditor();
	PropList->ClearChildren();
	PropButtons.Reset();
	if (!Editor || !Editor->IsActive() || !ensureMsgf(PropButtonClass, TEXT("PropButtonClass is not set in %s"), *GetName()))
	{
		return;
	}

	for (const FTDCustomPropType& PropType : Editor->GetLevel().Era->CustomLevelTheme.Props)
	{
		UTDLevelEditorPropButtonWidget* PropButton = CreateWidget<UTDLevelEditorPropButtonWidget>(this, PropButtonClass);
		PropButton->SetProp(PropType.Id, PropType.Icon);
		PropList->AddChild(PropButton);
		PropButtons.Add(PropButton);
	}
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
	EraserButton->SetIsEnabled(Editor->GetTool() != ETDLevelEditorTool::Eraser);
	const bool bPropTool = Editor->GetTool() == ETDLevelEditorTool::Prop;
	for (UTDLevelEditorPropButtonWidget* PropButton : PropButtons)
	{
		PropButton->SetSelected(bPropTool && PropButton->GetPropId() == Editor->GetSelectedProp());
	}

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

void UTDLevelEditorWidget::HandleEraserClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->SetTool(ETDLevelEditorTool::Eraser);
	}
}

void UTDLevelEditorWidget::HandleSettingsClicked()
{
	ATDHUD* HUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr;
	if (HUD && ensureMsgf(SettingsClass, TEXT("SettingsClass is not set in %s"), *GetName()))
	{
		HUD->PushWidget(ETDUILayer::Menu, SettingsClass);
	}
}

void UTDLevelEditorWidget::HandleWavesClicked()
{
	ATDHUD* HUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr;
	if (HUD && ensureMsgf(WavesClass, TEXT("WavesClass is not set in %s"), *GetName()))
	{
		HUD->PushWidget(ETDUILayer::Menu, WavesClass);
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
