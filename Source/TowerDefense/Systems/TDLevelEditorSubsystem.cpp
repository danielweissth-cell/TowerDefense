#include "Systems/TDLevelEditorSubsystem.h"

#include "Core/TDGameMode.h"
#include "Core/TDGameplayTags.h"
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
	TArray<FIntPoint>& Cells = Level.Roads[ActiveRoad].Cells;
	if (ActiveRoad > 0 && Level.Roads[0].Cells.IsEmpty())
	{
		return TDGameplayTags::Editor_Hint_FirstRoadFirst;
	}

	// A tap on the last cell takes one step back.
	if (!Cells.IsEmpty() && Cells.Last() == Cell)
	{
		Cells.Pop();
		return FGameplayTag();
	}
	if (!FTDCustomLevelRules::IsCellFree(Level, Cell))
	{
		return TDGameplayTags::Editor_Hint_CellTaken;
	}
	if (Cells.IsEmpty())
	{
		if (!FTDCustomLevelRules::IsOnEdge(Level, Cell))
		{
			return TDGameplayTags::Editor_Hint_StartAtEdge;
		}
		Cells.Add(Cell);
		return FGameplayTag();
	}

	int32 JoinedRoad = INDEX_NONE;
	int32 JoinedCell = INDEX_NONE;
	if (FTDCustomLevelRules::FindRoadEnd(Level, ActiveRoad, JoinedRoad, JoinedCell))
	{
		return TDGameplayTags::Editor_Hint_RoadFinished;
	}
	const FIntPoint Step = Cell - Cells.Last();
	if (FMath::Abs(Step.X) + FMath::Abs(Step.Y) != 1)
	{
		return TDGameplayTags::Editor_Hint_NotNextToRoad;
	}
	Cells.Add(Cell);
	return FGameplayTag();
}

FGameplayTag UTDLevelEditorSubsystem::TapHeadquarters(const FIntPoint& Cell)
{
	if (Cell == Level.HeadquartersCell)
	{
		return FGameplayTag();
	}
	if (!FTDCustomLevelRules::IsCellFree(Level, Cell))
	{
		return TDGameplayTags::Editor_Hint_CellTaken;
	}
	Level.HeadquartersCell = Cell;
	return FGameplayTag();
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
		CustomLevels->PlayLevel(Slot);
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
