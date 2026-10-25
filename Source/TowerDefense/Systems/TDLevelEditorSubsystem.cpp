#include "Systems/TDLevelEditorSubsystem.h"

#include "Core/TDGameMode.h"
#include "Core/TDGameplayTags.h"
#include "Core/TDProjectSettings.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDEraData.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Level/TDCustomLevelBuilder.h"
#include "Systems/TDBuildGridSubsystem.h"
#include "Systems/TDCustomLevelRules.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "TowerDefense.h"

namespace TDLevelEditor
{
	/** Roads a level may have. */
	constexpr int32 MaxRoads = 2;
}

void UTDLevelEditorSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const UTDCustomLevelSubsystem* CustomLevels = InWorld.GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const FTDCustomLevel* SavedLevel = CustomLevels ? CustomLevels->GetLevel(CustomLevels->GetPlayingSlot()) : nullptr;
	if (!CustomLevels || !CustomLevels->IsEditing() || !SavedLevel || !SavedLevel->IsUsed())
	{
		return;
	}

	bIsActive = true;
	Slot = CustomLevels->GetPlayingSlot();
	Level = *SavedLevel;
	Level.Roads.SetNum(FMath::Max(Level.Roads.Num(), TDLevelEditor::MaxRoads));
	const TArray<FTDCustomPropType>& PropTypes = Level.Era->CustomLevelTheme.Props;
	SelectedProp = PropTypes.IsEmpty() ? NAME_None : PropTypes[0].Id;
	Rebuild();
}

bool UTDLevelEditorSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDLevelEditorSubsystem::SetTool(ETDLevelEditorTool NewTool)
{
	Tool = NewTool;
	LastHint = FGameplayTag();
	OnEditorChanged.Broadcast();
}

void UTDLevelEditorSubsystem::SetActiveRoad(int32 RoadIndex)
{
	ActiveRoad = FMath::Clamp(RoadIndex, 0, TDLevelEditor::MaxRoads - 1);
	Tool = ETDLevelEditorTool::Road;
	LastHint = FGameplayTag();
	OnEditorChanged.Broadcast();
}

void UTDLevelEditorSubsystem::SelectProp(const FName& PropId)
{
	if (!bIsActive || !Level.Era->CustomLevelTheme.FindProp(PropId))
	{
		return;
	}

	SelectedProp = PropId;
	Tool = ETDLevelEditorTool::Prop;
	LastHint = FGameplayTag();
	OnEditorChanged.Broadcast();
}

void UTDLevelEditorSubsystem::SetLevelName(const FText& NewName)
{
	const int32 MaxLength = GetDefault<UTDProjectSettings>()->CustomLevelNameMaxLength;
	// The player's own words: shown as typed, never translated.
	const FText Name = FText::AsCultureInvariant(NewName.ToString().TrimStartAndEnd().Left(MaxLength));
	if (!bIsActive || Name.EqualTo(Level.Name))
	{
		return;
	}

	Level.Name = Name;
	MarkSettingsChanged();
}

void UTDLevelEditorSubsystem::ChangeStartingGold(int32 Steps)
{
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	const int32 Gold = FMath::Clamp(Level.StartingGold + Steps * Settings->CustomLevelGoldStep, Settings->CustomLevelMinGold,
		Settings->CustomLevelMaxGold);
	if (bIsActive && Gold != Level.StartingGold)
	{
		Level.StartingGold = Gold;
		MarkSettingsChanged();
	}
}

void UTDLevelEditorSubsystem::ChangeStartingLives(int32 Steps)
{
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	const int32 Lives = FMath::Clamp(Level.StartingLives + Steps, Settings->CustomLevelMinLives, Settings->CustomLevelMaxLives);
	if (bIsActive && Lives != Level.StartingLives)
	{
		Level.StartingLives = Lives;
		MarkSettingsChanged();
	}
}

int32 UTDLevelEditorSubsystem::CountResizeLoss(const FIntPoint& NewSize) const
{
	FTDCustomLevel Resized = Level;
	return FTDCustomLevelRules::Resize(Resized, NewSize);
}

void UTDLevelEditorSubsystem::ResizeBoard(const FIntPoint& NewSize)
{
	if (!bIsActive || NewSize == Level.GridSize)
	{
		return;
	}

	FTDCustomLevelRules::Resize(Level, NewSize);
	if (ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorld()->GetWorldSettings()))
	{
		WorldSettings->SetRuntimeGrid(FTDCustomLevelBuilder::GetGridOrigin(Level), Level.GridSize);
	}
	LastHint = FGameplayTag();
	MarkChanged();
}

FTDWaveGroup UTDLevelEditorSubsystem::MakeNewGroup() const
{
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	FTDWaveGroup Group;
	Group.Enemy = Level.Era->Enemies.IsEmpty() ? nullptr : Level.Era->Enemies[0];
	Group.Count = Settings->CustomLevelNewGroupCount;
	const TArray<float>& Intervals = Settings->CustomLevelSpawnIntervals;
	Group.SpawnInterval = Intervals.IsEmpty() ? 1.0f : Intervals[Intervals.Num() / 2];
	return Group;
}

FTDWaveGroup* UTDLevelEditorSubsystem::FindGroup(int32 WaveIndex, int32 GroupIndex)
{
	return bIsActive && Level.Waves.IsValidIndex(WaveIndex) && Level.Waves[WaveIndex].Groups.IsValidIndex(GroupIndex)
		? &Level.Waves[WaveIndex].Groups[GroupIndex]
		: nullptr;
}

int32 UTDLevelEditorSubsystem::AddWave()
{
	if (!bIsActive || Level.Waves.Num() >= GetDefault<UTDProjectSettings>()->CustomLevelMaxWaves)
	{
		return INDEX_NONE;
	}

	FTDWave Wave;
	if (Level.Waves.IsEmpty())
	{
		Wave.Groups.Add(MakeNewGroup());
	}
	else
	{
		Wave = Level.Waves.Last();
	}
	const int32 WaveIndex = Level.Waves.Add(Wave);
	MarkSettingsChanged();
	return WaveIndex;
}

void UTDLevelEditorSubsystem::RemoveWave(int32 WaveIndex)
{
	if (bIsActive && Level.Waves.IsValidIndex(WaveIndex))
	{
		Level.Waves.RemoveAt(WaveIndex);
		MarkSettingsChanged();
	}
}

void UTDLevelEditorSubsystem::AddWaveGroup(int32 WaveIndex)
{
	if (bIsActive && Level.Waves.IsValidIndex(WaveIndex)
		&& Level.Waves[WaveIndex].Groups.Num() < GetDefault<UTDProjectSettings>()->CustomLevelMaxWaveGroups)
	{
		Level.Waves[WaveIndex].Groups.Add(MakeNewGroup());
		MarkSettingsChanged();
	}
}

void UTDLevelEditorSubsystem::RemoveWaveGroup(int32 WaveIndex, int32 GroupIndex)
{
	if (FindGroup(WaveIndex, GroupIndex))
	{
		Level.Waves[WaveIndex].Groups.RemoveAt(GroupIndex);
		MarkSettingsChanged();
	}
}

void UTDLevelEditorSubsystem::SetGroupEnemy(int32 WaveIndex, int32 GroupIndex, UTDEnemyData* Enemy)
{
	FTDWaveGroup* Group = FindGroup(WaveIndex, GroupIndex);
	if (Group && Enemy && Group->Enemy != Enemy && Level.Era->Enemies.Contains(Enemy))
	{
		Group->Enemy = Enemy;
		MarkSettingsChanged();
	}
}

void UTDLevelEditorSubsystem::ChangeGroupCount(int32 WaveIndex, int32 GroupIndex, int32 Steps)
{
	FTDWaveGroup* Group = FindGroup(WaveIndex, GroupIndex);
	const int32 Count = Group ? FMath::Clamp(Group->Count + Steps, 1, GetDefault<UTDProjectSettings>()->CustomLevelMaxGroupCount) : 0;
	if (Group && Count != Group->Count)
	{
		Group->Count = Count;
		MarkSettingsChanged();
	}
}

int32 UTDLevelEditorSubsystem::FindSpawnIntervalIndex(float SpawnInterval)
{
	const TArray<float>& Intervals = GetDefault<UTDProjectSettings>()->CustomLevelSpawnIntervals;
	int32 Closest = 0;
	for (int32 Index = 1; Index < Intervals.Num(); ++Index)
	{
		if (FMath::Abs(Intervals[Index] - SpawnInterval) < FMath::Abs(Intervals[Closest] - SpawnInterval))
		{
			Closest = Index;
		}
	}
	return Closest;
}

void UTDLevelEditorSubsystem::CycleGroupSpawnInterval(int32 WaveIndex, int32 GroupIndex)
{
	const TArray<float>& Intervals = GetDefault<UTDProjectSettings>()->CustomLevelSpawnIntervals;
	if (FTDWaveGroup* Group = Intervals.IsEmpty() ? nullptr : FindGroup(WaveIndex, GroupIndex))
	{
		Group->SpawnInterval = Intervals[(FindSpawnIntervalIndex(Group->SpawnInterval) + 1) % Intervals.Num()];
		MarkSettingsChanged();
	}
}

void UTDLevelEditorSubsystem::ChangeGroupStartDelay(int32 WaveIndex, int32 GroupIndex, int32 Steps)
{
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	FTDWaveGroup* Group = FindGroup(WaveIndex, GroupIndex);
	if (!Group)
	{
		return;
	}

	const float Delay = FMath::Clamp(Group->StartDelay + Steps * Settings->CustomLevelStartDelayStep, 0.0f,
		Settings->CustomLevelMaxStartDelay);
	if (!FMath::IsNearlyEqual(Delay, Group->StartDelay))
	{
		Group->StartDelay = Delay;
		MarkSettingsChanged();
	}
}

int32 UTDLevelEditorSubsystem::GetRoadCount() const
{
	int32 Count = 0;
	for (const FTDCustomRoad& Road : Level.Roads)
	{
		Count += Road.Cells.IsEmpty() ? 0 : 1;
	}
	return Count;
}

void UTDLevelEditorSubsystem::CycleGroupRoad(int32 WaveIndex, int32 GroupIndex)
{
	FTDWaveGroup* Group = FindGroup(WaveIndex, GroupIndex);
	if (!Group)
	{
		return;
	}

	// Any route, then road 0, road 1...: the route ids of the roads (FTDCustomLevelBuilder).
	int32 RoadIndex = INDEX_NONE;
	if (!Group->PathId.IsNone())
	{
		LexTryParseString(RoadIndex, *Group->PathId.ToString());
	}
	RoadIndex = RoadIndex + 1 < GetRoadCount() ? RoadIndex + 1 : INDEX_NONE;
	Group->PathId = RoadIndex == INDEX_NONE ? NAME_None : FName(*FString::FromInt(RoadIndex));
	MarkSettingsChanged();
}

void UTDLevelEditorSubsystem::TapCell(const FIntPoint& Cell)
{
	if (!bIsActive || !FTDCustomLevelRules::IsInside(Level, Cell))
	{
		return;
	}

	switch (Tool)
	{
	case ETDLevelEditorTool::Road:
		LastHint = TapRoad(Cell);
		break;
	case ETDLevelEditorTool::Headquarters:
		LastHint = TapHeadquarters(Cell);
		break;
	case ETDLevelEditorTool::Prop:
		LastHint = TapProp(Cell);
		break;
	case ETDLevelEditorTool::Eraser:
		LastHint = TapEraser(Cell);
		break;
	}

	if (LastHint.IsValid())
	{
		OnEditorChanged.Broadcast();
	}
	else
	{
		MarkChanged();
	}
}

FGameplayTag UTDLevelEditorSubsystem::TapRoad(const FIntPoint& Cell)
{
	if (ActiveRoad > 0 && Level.Roads[0].Cells.IsEmpty())
	{
		return TDGameplayTags::Editor_Hint_FirstRoadFirst;
	}

	const TArray<FIntPoint>& Cells = Level.Roads[ActiveRoad].Cells;
	if (Cells.IsEmpty())
	{
		if (!FTDCustomLevelRules::IsCellFree(Level, Cell))
		{
			return TDGameplayTags::Editor_Hint_CellTaken;
		}
		if (!FTDCustomLevelRules::IsOnEdge(Level, Cell))
		{
			return TDGameplayTags::Editor_Hint_StartAtEdge;
		}
		Level.Roads[ActiveRoad].Cells.Add(Cell);
		return FGameplayTag();
	}

	int32 JoinedRoad = INDEX_NONE;
	int32 JoinedCell = INDEX_NONE;
	if (FTDCustomLevelRules::FindRoadEnd(Level, ActiveRoad, JoinedRoad, JoinedCell))
	{
		return TDGameplayTags::Editor_Hint_RoadFinished;
	}

	// The road grows in a straight line up to the tapped cell, or until it reaches the headquarters or another road.
	const FIntPoint Offset = Cell - Cells.Last();
	if ((Offset.X != 0) == (Offset.Y != 0))
	{
		return TDGameplayTags::Editor_Hint_NotNextToRoad;
	}
	const FIntPoint Step(FMath::Sign(Offset.X), FMath::Sign(Offset.Y));
	FTDCustomLevel Grown = Level;
	TArray<FIntPoint>& GrownCells = Grown.Roads[ActiveRoad].Cells;
	while (GrownCells.Last() != Cell
		&& !FTDCustomLevelRules::FindRoadEnd(Grown, ActiveRoad, JoinedRoad, JoinedCell))
	{
		const FIntPoint Next = GrownCells.Last() + Step;
		if (!FTDCustomLevelRules::IsCellFree(Grown, Next))
		{
			return TDGameplayTags::Editor_Hint_CellTaken;
		}
		GrownCells.Add(Next);
	}
	Level = MoveTemp(Grown);
	return FGameplayTag();
}

FGameplayTag UTDLevelEditorSubsystem::TapHeadquarters(const FIntPoint& Cell)
{
	if (Cell == Level.HeadquartersCell)
	{
		Level.HeadquartersQuarterTurns = (Level.HeadquartersQuarterTurns + 1) % 4;
		return FGameplayTag();
	}
	if (!FTDCustomLevelRules::IsCellFree(Level, Cell))
	{
		return TDGameplayTags::Editor_Hint_CellTaken;
	}
	Level.HeadquartersCell = Cell;
	return FGameplayTag();
}

FGameplayTag UTDLevelEditorSubsystem::TapProp(const FIntPoint& Cell)
{
	const int32 PropIndex = FTDCustomLevelRules::FindPropAt(Level, Cell);
	if (PropIndex != INDEX_NONE)
	{
		FTDCustomProp& Prop = Level.Props[PropIndex];
		if (Prop.PropId == SelectedProp)
		{
			Prop.QuarterTurns = (Prop.QuarterTurns + 1) % 4;
		}
		else
		{
			Prop.PropId = SelectedProp;
		}
		return FGameplayTag();
	}
	if (!FTDCustomLevelRules::IsCellFree(Level, Cell))
	{
		return TDGameplayTags::Editor_Hint_CellTaken;
	}

	FTDCustomProp& Prop = Level.Props.AddDefaulted_GetRef();
	Prop.Cell = Cell;
	Prop.PropId = SelectedProp;
	return FGameplayTag();
}

FGameplayTag UTDLevelEditorSubsystem::TapEraser(const FIntPoint& Cell)
{
	return FTDCustomLevelRules::EraseAt(Level, Cell) ? FGameplayTag() : TDGameplayTags::Editor_Hint_NothingToErase;
}

FGameplayTagContainer UTDLevelEditorSubsystem::GetProblems() const
{
	return FTDCustomLevelRules::GetProblems(Level);
}

void UTDLevelEditorSubsystem::Save()
{
	UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	if (!bIsActive || !CustomLevels)
	{
		return;
	}

	// Empty road slots are an editor convenience, not part of the level.
	FTDCustomLevel Saved = Level;
	Saved.Roads.RemoveAll([](const FTDCustomRoad& Road) { return Road.Cells.IsEmpty(); });
	CustomLevels->SaveLevel(Slot, Saved);
	bIsDirty = false;
	OnEditorChanged.Broadcast();
}

void UTDLevelEditorSubsystem::TestPlay()
{
	if (!GetProblems().IsEmpty())
	{
		return;
	}

	Save();
	if (UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->PlayLevel(Slot, true);
	}
}

void UTDLevelEditorSubsystem::Exit()
{
	Save();
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->ReturnToMainMenu();
	}
}

void UTDLevelEditorSubsystem::MarkChanged()
{
	bIsDirty = true;
	Rebuild();
}

void UTDLevelEditorSubsystem::MarkSettingsChanged()
{
	bIsDirty = true;
	OnEditorChanged.Broadcast();
}

void UTDLevelEditorSubsystem::Rebuild()
{
	for (AActor* Actor : SpawnedActors)
	{
		if (IsValid(Actor))
		{
			Actor->Destroy();
		}
	}
	SpawnedActors = FTDCustomLevelBuilder::BuildWorld(GetWorld(), Level, false);

	if (UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>())
	{
		Grid->Reinitialize();
	}
	OnEditorChanged.Broadcast();
}
