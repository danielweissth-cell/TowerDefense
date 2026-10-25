#include "UI/TDLevelEditorGroupWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Core/TDProjectSettings.h"
#include "Data/TDEnemyData.h"
#include "Data/TDEraData.h"
#include "Engine/World.h"
#include "Systems/TDLevelEditorSubsystem.h"
#include "UI/TDLevelEditorEnemyButtonWidget.h"

void UTDLevelEditorGroupWidget::NativeConstruct()
{
	Super::NativeConstruct();

	CountMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCountMinusClicked);
	CountPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCountPlusClicked);
	IntervalButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleIntervalClicked);
	DelayMinusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleDelayMinusClicked);
	DelayPlusButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleDelayPlusClicked);
	RoadButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRoadClicked);
	RemoveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRemoveClicked);
}

UTDLevelEditorSubsystem* UTDLevelEditorGroupWidget::GetEditor() const
{
	return GetWorld() ? GetWorld()->GetSubsystem<UTDLevelEditorSubsystem>() : nullptr;
}

void UTDLevelEditorGroupWidget::SetGroup(int32 InWaveIndex, int32 InGroupIndex)
{
	WaveIndex = InWaveIndex;
	GroupIndex = InGroupIndex;
	const UTDLevelEditorSubsystem* Editor = GetEditor();
	const FTDCustomLevel* Level = Editor && Editor->IsActive() ? &Editor->GetLevel() : nullptr;
	if (!Level || !Level->Waves.IsValidIndex(WaveIndex) || !Level->Waves[WaveIndex].Groups.IsValidIndex(GroupIndex))
	{
		return;
	}

	const FTDWaveGroup& Group = Level->Waves[WaveIndex].Groups[GroupIndex];
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();

	const TArray<TObjectPtr<UTDEnemyData>>& Enemies = Level->Era->Enemies;
	if (EnemyList->GetChildrenCount() != Enemies.Num() && ensureMsgf(EnemyButtonClass, TEXT("EnemyButtonClass is not set in %s"), *GetName()))
	{
		EnemyList->ClearChildren();
		for (UTDEnemyData* Enemy : Enemies)
		{
			UTDLevelEditorEnemyButtonWidget* EnemyButton = CreateWidget<UTDLevelEditorEnemyButtonWidget>(this, EnemyButtonClass);
			EnemyButton->SetEnemy(Enemy);
			EnemyButton->OnEnemyClicked.BindUObject(this, &ThisClass::HandleEnemyClicked);
			EnemyList->AddChild(EnemyButton);
		}
	}
	for (UWidget* Child : EnemyList->GetAllChildren())
	{
		UTDLevelEditorEnemyButtonWidget* EnemyButton = Cast<UTDLevelEditorEnemyButtonWidget>(Child);
		if (EnemyButton)
		{
			EnemyButton->SetSelected(EnemyButton->GetEnemy() == Group.Enemy);
		}
	}
	EnemyNameText->SetText(Group.Enemy ? Group.Enemy->DisplayName : FText::GetEmpty());

	CountText->SetText(FText::AsNumber(Group.Count));
	CountMinusButton->SetIsEnabled(Group.Count > 1);
	CountPlusButton->SetIsEnabled(Group.Count < Settings->CustomLevelMaxGroupCount);

	const int32 IntervalIndex = UTDLevelEditorSubsystem::FindSpawnIntervalIndex(Group.SpawnInterval);
	IntervalText->SetText(IntervalTexts.IsValidIndex(IntervalIndex) ? IntervalTexts[IntervalIndex] : FText::AsNumber(Group.SpawnInterval));

	FFormatNamedArguments DelayArguments;
	DelayArguments.Add(TEXT("Seconds"), FText::AsNumber(Group.StartDelay));
	DelayText->SetText(FText::Format(DelayFormat, DelayArguments));
	DelayMinusButton->SetIsEnabled(Group.StartDelay > 0.0f);
	DelayPlusButton->SetIsEnabled(Group.StartDelay < Settings->CustomLevelMaxStartDelay);

	RoadPanel->SetVisibility(Editor->GetRoadCount() > 1 ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	int32 RoadIndex = INDEX_NONE;
	if (!Group.PathId.IsNone() && LexTryParseString(RoadIndex, *Group.PathId.ToString()))
	{
		FFormatNamedArguments RoadArguments;
		RoadArguments.Add(TEXT("Number"), FText::AsNumber(RoadIndex + 1));
		RoadText->SetText(FText::Format(RoadFormat, RoadArguments));
	}
	else
	{
		RoadText->SetText(RoadAnyText);
	}
}

void UTDLevelEditorGroupWidget::HandleEnemyClicked(UTDEnemyData* Enemy)
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->SetGroupEnemy(WaveIndex, GroupIndex, Enemy);
	}
}

void UTDLevelEditorGroupWidget::HandleCountMinusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeGroupCount(WaveIndex, GroupIndex, -1);
	}
}

void UTDLevelEditorGroupWidget::HandleCountPlusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeGroupCount(WaveIndex, GroupIndex, 1);
	}
}

void UTDLevelEditorGroupWidget::HandleIntervalClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->CycleGroupSpawnInterval(WaveIndex, GroupIndex);
	}
}

void UTDLevelEditorGroupWidget::HandleDelayMinusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeGroupStartDelay(WaveIndex, GroupIndex, -1);
	}
}

void UTDLevelEditorGroupWidget::HandleDelayPlusClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->ChangeGroupStartDelay(WaveIndex, GroupIndex, 1);
	}
}

void UTDLevelEditorGroupWidget::HandleRoadClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->CycleGroupRoad(WaveIndex, GroupIndex);
	}
}

void UTDLevelEditorGroupWidget::HandleRemoveClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetEditor())
	{
		Editor->RemoveWaveGroup(WaveIndex, GroupIndex);
	}
}
