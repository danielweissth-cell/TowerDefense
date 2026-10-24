#pragma once

#include "CoreMinimal.h"

class AActor;
class ATDTileLayer;
class UStaticMesh;
class UTDLevelData;
class UWorld;
struct FTDCustomLevel;

/** Turns a player-made level (FTDCustomLevel) into level data and into the actors of the custom level map. */
class TOWERDEFENSE_API FTDCustomLevelBuilder
{
public:
	/** Level data for the game systems: the era's towers and stars rules with the level's waves, gold and lives. */
	static UTDLevelData* CreateLevelData(UObject* Outer, const FTDCustomLevel& Level);

	/** Grid corner of a level's board: the board is centered on the world origin. */
	static FVector GetGridOrigin(const FTDCustomLevel& Level);

	/**
	 * Spawns the tiles, the headquarters and, with bWithRoutes, the enemy routes (road and air) on the custom level
	 * map. For play, call before the world begins play, so the build grid and the camera see them. Returns the spawned
	 * actors (the level editor removes them to rebuild).
	 */
	static TArray<AActor*> BuildWorld(UWorld* World, const FTDCustomLevel& Level, bool bWithRoutes);
};
