#include "UI/TDLevelEditorWaveButtonWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Data/TDWaveTypes.h"
#include "UI/TDLevelEditorEnemyChipWidget.h"

void UTDLevelEditorWaveButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDLevelEditorWaveButtonWidget::SetWave(int32 InWaveIndex, const FTDWave& Wave, bool bSelected)
{
	WaveIndex = InWaveIndex;
	NumberText->SetText(FText::AsNumber(WaveIndex + 1));
	Button->SetIsEnabled(!bSelected);
	if (!ensureMsgf(ChipClass, TEXT("ChipClass is not set in %s"), *GetName()))
	{
		return;
	}

	while (ChipList->GetChildrenCount() > Wave.Groups.Num())
	{
		ChipList->RemoveChildAt(ChipList->GetChildrenCount() - 1);
	}
	while (ChipList->GetChildrenCount() < Wave.Groups.Num())
	{
		ChipList->AddChild(CreateWidget<UTDLevelEditorEnemyChipWidget>(this, ChipClass));
	}
	for (int32 GroupIndex = 0; GroupIndex < Wave.Groups.Num(); ++GroupIndex)
	{
		const FTDWaveGroup& Group = Wave.Groups[GroupIndex];
		CastChecked<UTDLevelEditorEnemyChipWidget>(ChipList->GetChildAt(GroupIndex))->SetGroup(Group.Enemy, Group.Count);
	}
}

void UTDLevelEditorWaveButtonWidget::HandleClicked()
{
	OnWaveClicked.ExecuteIfBound(WaveIndex);
}
