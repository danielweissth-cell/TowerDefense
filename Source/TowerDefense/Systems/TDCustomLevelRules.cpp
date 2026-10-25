#include "Systems/TDCustomLevelRules.h"

#include "Core/TDGameplayTags.h"
#include "Data/TDCustomLevel.h"

namespace TDCustomLevelRules
{
	bool AreNeighbors(const FIntPoint& A, const FIntPoint& B)
	{
		return FMath::Abs(A.X - B.X) + FMath::Abs(A.Y - B.Y) == 1;
	}
}

bool FTDCustomLevelRules::IsInside(const FTDCustomLevel& Level, const FIntPoint& Cell)
{
	return Cell.X >= 0 && Cell.Y >= 0 && Cell.X < Level.GridSize.X && Cell.Y < Level.GridSize.Y;
}

bool FTDCustomLevelRules::IsOnEdge(const FTDCustomLevel& Level, const FIntPoint& Cell)
{
	return IsInside(Level, Cell) && GetOutwardSide(Level, Cell) != FIntPoint::ZeroValue;
}

FIntPoint FTDCustomLevelRules::GetOutwardSide(const FTDCustomLevel& Level, const FIntPoint& Cell)
{
	if (Cell.X == 0) { return FIntPoint(-1, 0); }
	if (Cell.X == Level.GridSize.X - 1) { return FIntPoint(1, 0); }
	if (Cell.Y == 0) { return FIntPoint(0, -1); }
	if (Cell.Y == Level.GridSize.Y - 1) { return FIntPoint(0, 1); }
	return FIntPoint::ZeroValue;
}

int32 FTDCustomLevelRules::FindRoadAt(const FTDCustomLevel& Level, const FIntPoint& Cell)
{
	return Level.Roads.IndexOfByPredicate([&Cell](const FTDCustomRoad& Road) { return Road.Cells.Contains(Cell); });
}

int32 FTDCustomLevelRules::FindPropAt(const FTDCustomLevel& Level, const FIntPoint& Cell)
{
	return Level.Props.IndexOfByPredicate([&Cell](const FTDCustomProp& Prop) { return Prop.Cell == Cell; });
}

bool FTDCustomLevelRules::IsCellFree(const FTDCustomLevel& Level, const FIntPoint& Cell)
{
	return IsInside(Level, Cell) && Cell != Level.HeadquartersCell && FindRoadAt(Level, Cell) == INDEX_NONE
		&& FindPropAt(Level, Cell) == INDEX_NONE;
}

bool FTDCustomLevelRules::FindRoadEnd(const FTDCustomLevel& Level, int32 RoadIndex, int32& OutRoad, int32& OutCell)
{
	using namespace TDCustomLevelRules;

	OutRoad = INDEX_NONE;
	OutCell = INDEX_NONE;
	if (!Level.Roads.IsValidIndex(RoadIndex) || Level.Roads[RoadIndex].Cells.IsEmpty())
	{
		return false;
	}

	const FIntPoint& Last = Level.Roads[RoadIndex].Cells.Last();
	if (Level.HeadquartersCell != FIntPoint::NoneValue && AreNeighbors(Last, Level.HeadquartersCell))
	{
		return true;
	}
	for (int32 Other = 0; Other < RoadIndex; ++Other)
	{
		const int32 CellIndex = Level.Roads[Other].Cells.IndexOfByPredicate(
			[&Last](const FIntPoint& Cell) { return AreNeighbors(Last, Cell); });
		if (CellIndex != INDEX_NONE)
		{
			OutRoad = Other;
			OutCell = CellIndex;
			return true;
		}
	}
	return false;
}

bool FTDCustomLevelRules::DoesRoadReachHeadquarters(const FTDCustomLevel& Level, int32 RoadIndex)
{
	// Joins only go to earlier roads, so this ends.
	int32 JoinedRoad = INDEX_NONE;
	int32 JoinedCell = INDEX_NONE;
	if (!FindRoadEnd(Level, RoadIndex, JoinedRoad, JoinedCell))
	{
		return false;
	}
	return JoinedRoad == INDEX_NONE || DoesRoadReachHeadquarters(Level, JoinedRoad);
}

FGameplayTagContainer FTDCustomLevelRules::GetProblems(const FTDCustomLevel& Level)
{
	FGameplayTagContainer Problems;
	if (Level.HeadquartersCell == FIntPoint::NoneValue)
	{
		Problems.AddTag(TDGameplayTags::Editor_Problem_NoHeadquarters);
	}
	if (!Level.Roads.ContainsByPredicate([](const FTDCustomRoad& Road) { return !Road.Cells.IsEmpty(); }))
	{
		Problems.AddTag(TDGameplayTags::Editor_Problem_NoRoad);
	}
	for (int32 RoadIndex = 0; RoadIndex < Level.Roads.Num(); ++RoadIndex)
	{
		const FTDCustomRoad& Road = Level.Roads[RoadIndex];
		if (Road.Cells.IsEmpty())
		{
			continue;
		}
		// After a resize a road may no longer start on the edge.
		if (!IsOnEdge(Level, Road.Cells[0]))
		{
			Problems.AddTag(TDGameplayTags::Editor_Problem_RoadNotFromEdge);
		}
		if (!DoesRoadReachHeadquarters(Level, RoadIndex))
		{
			Problems.AddTag(TDGameplayTags::Editor_Problem_RoadNotConnected);
		}
	}
	if (Level.Waves.IsEmpty())
	{
		Problems.AddTag(TDGameplayTags::Editor_Problem_NoWaves);
	}
	if (Level.Waves.ContainsByPredicate([](const FTDWave& Wave) { return Wave.Groups.IsEmpty(); }))
	{
		Problems.AddTag(TDGameplayTags::Editor_Problem_EmptyWave);
	}
	return Problems;
}

bool FTDCustomLevelRules::EraseAt(FTDCustomLevel& Level, const FIntPoint& Cell)
{
	const int32 PropIndex = FindPropAt(Level, Cell);
	if (PropIndex != INDEX_NONE)
	{
		Level.Props.RemoveAt(PropIndex);
		return true;
	}
	if (Cell == Level.HeadquartersCell)
	{
		Level.HeadquartersCell = FIntPoint::NoneValue;
		return true;
	}
	const int32 RoadIndex = FindRoadAt(Level, Cell);
	if (RoadIndex != INDEX_NONE)
	{
		TArray<FIntPoint>& Cells = Level.Roads[RoadIndex].Cells;
		Cells.SetNum(Cells.IndexOfByKey(Cell));
		return true;
	}
	return false;
}

int32 FTDCustomLevelRules::Resize(FTDCustomLevel& Level, const FIntPoint& NewSize)
{
	Level.GridSize = NewSize;
	int32 Removed = 0;
	for (FTDCustomRoad& Road : Level.Roads)
	{
		const int32 FirstOutside =
			Road.Cells.IndexOfByPredicate([&Level](const FIntPoint& Cell) { return !IsInside(Level, Cell); });
		if (FirstOutside != INDEX_NONE)
		{
			Removed += Road.Cells.Num() - FirstOutside;
			Road.Cells.SetNum(FirstOutside);
		}
	}
	if (Level.HeadquartersCell != FIntPoint::NoneValue && !IsInside(Level, Level.HeadquartersCell))
	{
		Level.HeadquartersCell = FIntPoint::NoneValue;
		++Removed;
	}
	Removed += Level.Props.RemoveAll([&Level](const FTDCustomProp& Prop) { return !IsInside(Level, Prop.Cell); });
	return Removed;
}
