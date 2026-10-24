#pragma once

#include "CoreMinimal.h"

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

	/**
	 * Spawns the roads, the air route, the tiles and the headquarters on the custom level map. Call after the actors
	 * are initialized and before the world begins play, so the build grid and the camera see them.
	 */
	static void BuildWorld(UWorld* World, const FTDCustomLevel& Level);
};
