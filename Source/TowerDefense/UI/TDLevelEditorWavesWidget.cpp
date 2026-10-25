#include "UI/TDLevelEditorWavesWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Core/TDProjectSettings.h"
#include "Systems/TDLevelEditorSubsystem.h"
#include "UI/TDLevelEditorGroupWidget.h"
#include "UI/TDLevelEditorWaveButtonWidget.h"

void UTDLevelEditorWavesWidget::NativeConstruct()
{
	Super::NativeConstruct();

	AddWaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAddWaveClicked);
	RemoveWaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRemoveWaveClicked);
	AddGroupButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAddGroupClicked);
	CloseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCloseClicked);
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
	}
	Refresh();
}

void UTDLevelEditorWavesWidget::NativeDestruct()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->OnEditorChanged.RemoveDynamic(this, &ThisClass::Refresh);
	}

	Super::NativeDestruct();
}

void UTDLevelEditorWavesWidget::Refresh()
{
	const UTDLevelEditorSubsystem* Editor = GetEditor();
	if (!Editor || !Editor->IsActive() || !ensureMsgf(WaveButtonClass && GroupClass, TEXT("Widget classes are not set in %s"), *GetName()))
	{
		return;
	}

	const TArray<FTDWave>& Waves = Editor->GetLevel().Waves;
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	OpenWave = FMath::Clamp(OpenWave, 0, FMath::Max(Waves.Num() - 1, 0));

	// The rows are reused, so the list keeps its scroll position while the player edits.
	while (WaveList->GetChildrenCount() > Waves.Num())
	{
		WaveList->RemoveChildAt(WaveList->GetChildrenCount() - 1);
	}
	while (WaveList->GetChildrenCount() < Waves.Num())
	{
		UTDLevelEditorWaveButtonWidget* WaveButton = CreateWidget<UTDLevelEditorWaveButtonWidget>(this, WaveButtonClass);
		WaveButton->OnWaveClicked.BindUObject(this, &ThisClass::HandleWaveClicked);
		WaveList->AddChild(WaveButton);
	}
	for (int32 WaveIndex = 0; WaveIndex < Waves.Num(); ++WaveIndex)
	{
		CastChecked<UTDLevelEditorWaveButtonWidget>(WaveList->GetChildAt(WaveIndex))->SetWave(WaveIndex, Waves[WaveIndex], WaveIndex == OpenWave);
	}
	AddWaveButton->SetIsEnabled(Waves.Num() < Settings->CustomLevelMaxWaves);
	RemoveWaveButton->SetIsEnabled(Waves.IsValidIndex(OpenWave));

	const int32 GroupCount = Waves.IsValidIndex(OpenWave) ? Waves[OpenWave].Groups.Num() : 0;
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Number"), FText::AsNumber(OpenWave + 1));
	WaveTitle->SetText(Waves.IsValidIndex(OpenWave) ? FText::Format(WaveTitleFormat, Arguments) : FText::GetEmpty());
	while (GroupList->GetChildrenCount() > GroupCount)
	{
		GroupList->RemoveChildAt(GroupList->GetChildrenCount() - 1);
	}
	while (GroupList->GetChildrenCount() < GroupCount)
	{
		GroupList->AddChild(CreateWidget<UTDLevelEditorGroupWidget>(this, GroupClass));
	}
	for (int32 GroupIndex = 0; GroupIndex < GroupCount; ++GroupIndex)
	{
		CastChecked<UTDLevelEditorGroupWidget>(GroupList->GetChildAt(GroupIndex))->SetGroup(OpenWave, GroupIndex);
	}
	AddGroupButton->SetIsEnabled(Waves.IsValidIndex(OpenWave) && GroupCount < Settings->CustomLevelMaxWaveGroups);
}

void UTDLevelEditorWavesWidget::HandleWaveClicked(int32 WaveIndex)
{
	OpenWave = WaveIndex;
	Refresh();
}

void UTDLevelEditorWavesWidget::HandleAddWaveClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		// Open the new wave before the change refreshes the window.
		OpenWave = Editor->GetLevel().Waves.Num();
		if (Editor->AddWave() == INDEX_NONE)
		{
			OpenWave = Editor->GetLevel().Waves.Num() - 1;
		}
	}
}

void UTDLevelEditorWavesWidget::HandleRemoveWaveClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->RemoveWave(OpenWave);
	}
}

void UTDLevelEditorWavesWidget::HandleAddGroupClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->AddWaveGroup(OpenWave);
	}
}

void UTDLevelEditorWavesWidget::HandleCloseClicked()
{
	RemoveFromParent();
}
