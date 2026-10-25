#include "UI/TDLevelEditorSettingsWidget.h"

#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Core/TDProjectSettings.h"
#include "Engine/World.h"
#include "Systems/TDLevelEditorSubsystem.h"
#include "UI/TDLevelEditorSizeButtonWidget.h"

void UTDLevelEditorSettingsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NameBox->OnTextCommitted.AddUniqueDynamic(this, &ThisClass::HandleNameCommitted);
	GoldMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleGoldMinusClicked);
	GoldPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleGoldPlusClicked);
	LivesMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleLivesMinusClicked);
	LivesPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleLivesPlusClicked);
	ConfirmYesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmYesClicked);
	ConfirmNoButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmNoClicked);
	CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseClicked);
	ConfirmPanel->SetVisibility(ESlateVisibility::Collapsed);

	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
		NameBox->SetText(Editor->GetLevel().Name);
	}
	CreateSizeButtons();
	Refresh();
}

void UTDLevelEditorSettingsWidget::NativeDestruct()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.RemoveDynamic(this, &ThisClass::Refresh);
	}

	Super::NativeDestruct();
}

FReply UTDLevelEditorSettingsWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// A modal window: taps on its dimmed background must not reach the board behind it.
	return FReply::Handled();
}

FReply UTDLevelEditorSettingsWidget::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	return FReply::Handled();
}

FReply UTDLevelEditorSettingsWidget::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

UTDLevelEditorSubsystem* UTDLevelEditorSettingsWidget::GetEditor() const
{
	return GetWorld() ? GetWorld()->GetSubsystem<UTDLevelEditorSubsystem>() : nullptr;
}

void UTDLevelEditorSettingsWidget::CreateSizeButtons()
{
	SizeList->ClearChildren();
	SizeButtons.Reset();
	if (!ensureMsgf(SizeButtonClass, TEXT("SizeButtonClass is not set in %s"), *GetName()))
	{
		return;
	}

	for (const FIntPoint& Size : GetDefault<UTDProjectSettings>()->CustomLevelGridSizes)
	{
		UTDLevelEditorSizeButtonWidget* SizeButton = CreateWidget<UTDLevelEditorSizeButtonWidget>(this, SizeButtonClass);
		SizeButton->SetSize(Size);
		SizeButton->OnSizeClicked.BindUObject(this, &ThisClass::HandleSizeClicked);
		SizeList->AddChild(SizeButton);
		SizeButtons.Add(SizeButton);
	}
}

void UTDLevelEditorSettingsWidget::Refresh()
{
	const UTDLevelEditorSubsystem* Editor = GetEditor();
	if (!Editor || !Editor->IsActive())
	{
		return;
	}

	const FTDCustomLevel& Level = Editor->GetLevel();
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	GoldText->SetText(FText::AsNumber(Level.StartingGold));
	LivesText->SetText(FText::AsNumber(Level.StartingLives));
	GoldMinusButton->SetIsEnabled(Level.StartingGold > Settings->CustomLevelMinGold);
	GoldPlusButton->SetIsEnabled(Level.StartingGold < Settings->CustomLevelMaxGold);
	LivesMinusButton->SetIsEnabled(Level.StartingLives > Settings->CustomLevelMinLives);
	LivesPlusButton->SetIsEnabled(Level.StartingLives < Settings->CustomLevelMaxLives);
	for (UTDLevelEditorSizeButtonWidget* SizeButton : SizeButtons)
	{
		SizeButton->SetSelected(SizeButton->GetSize() == Level.GridSize);
	}
}

void UTDLevelEditorSettingsWidget::HandleNameCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->SetLevelName(Text);
		NameBox->SetText(Editor->GetLevel().Name);
	}
}

void UTDLevelEditorSettingsWidget::HandleGoldMinusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeStartingGold(-1);
	}
}

void UTDLevelEditorSettingsWidget::HandleGoldPlusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeStartingGold(1);
	}
}

void UTDLevelEditorSettingsWidget::HandleLivesMinusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeStartingLives(-1);
	}
}

void UTDLevelEditorSettingsWidget::HandleLivesPlusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeStartingLives(1);
	}
}

void UTDLevelEditorSettingsWidget::HandleSizeClicked(FIntPoint Size)
{
	UTDLevelEditorSubsystem* Editor = GetEditor();
	if (!Editor)
	{
		return;
	}

	const int32 Loss = Editor->CountResizeLoss(Size);
	if (Loss == 0)
	{
		Editor->ResizeBoard(Size);
		return;
	}

	PendingSize = Size;
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Count"), FText::AsNumber(Loss));
	ConfirmText->SetText(FText::Format(ResizeWarningFormat, Arguments));
	ConfirmPanel->SetVisibility(ESlateVisibility::Visible);
}

void UTDLevelEditorSettingsWidget::HandleConfirmYesClicked()
{
	ConfirmPanel->SetVisibility(ESlateVisibility::Collapsed);
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ResizeBoard(PendingSize);
	}
}

void UTDLevelEditorSettingsWidget::HandleConfirmNoClicked()
{
	ConfirmPanel->SetVisibility(ESlateVisibility::Collapsed);
}

void UTDLevelEditorSettingsWidget::HandleCloseClicked()
{
	// A name typed without pressing Enter still counts.
	HandleNameCommitted(NameBox->GetText(), ETextCommit::Default);
	RemoveFromParent();
}
