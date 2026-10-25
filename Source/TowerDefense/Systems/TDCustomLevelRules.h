#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

struct FTDCustomLevel;

/** Rules of a player-made level shared by the editor, the builder and the menus: cells, roads, problems, resizing. */
class TOWERDEFENSE_API FTDCustomLevelRules
{
public:
	static bool IsInside(const FTDCustomLevel& Level, const FIntPoint& Cell);

	/** True for a cell on the board edge (where roads enter). */
	static bool IsOnEdge(const FTDCustomLevel& Level, const FIntPoint& Cell);

	/** Board side a road leaves through from an edge cell (+X = 1,0 ...), ZeroValue for an inner cell. */
	static FIntPoint GetOutwardSide(const FTDCustomLevel& Level, const FIntPoint& Cell);

	/** Index of the road through a cell, INDEX_NONE if none. */
	static int32 FindRoadAt(const FTDCustomLevel& Level, const FIntPoint& Cell);

	/** Index of the decoration on a cell, INDEX_NONE if none. */
	static int32 FindPropAt(const FTDCustomLevel& Level, const FIntPoint& Cell);

	/** True if nothing (road, headquarters, decoration) takes the cell. */
	static bool IsCellFree(const FTDCustomLevel& Level, const FIntPoint& Cell);

	/**
	 * Where a road ends: next to the headquarters (OutRoad = INDEX_NONE) or next to a cell of an earlier road that it
	 * joins (OutRoad, OutCell). Returns false while the road leads nowhere yet.
	 */
	static bool FindRoadEnd(const FTDCustomLevel& Level, int32 RoadIndex, int32& OutRoad, int32& OutCell);

	/** True if the road leads to the headquarters, directly or through the roads it joins. */
	static bool DoesRoadReachHeadquarters(const FTDCustomLevel& Level, int32 RoadIndex);

	/** Editor.Problem.* tags of everything that stops the level from being played; empty = playable. */
	static FGameplayTagContainer GetProblems(const FTDCustomLevel& Level);

	/**
	 * Removes what takes a cell: a decoration, the headquarters, or a road from this cell to its end.
	 * Returns false if the cell was free.
	 */
	static bool EraseAt(FTDCustomLevel& Level, const FIntPoint& Cell);

	/**
	 * Changes the board size. Road cells outside cut their road there, a headquarters or a decoration outside is
	 * removed; nothing inside changes. Returns how many cells and decorations were removed.
	 */
	static int32 Resize(FTDCustomLevel& Level, const FIntPoint& NewSize);
};
