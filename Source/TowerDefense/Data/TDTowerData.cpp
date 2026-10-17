#include "Data/TDTowerData.h"

#include "Data/TDTowerStatsRow.h"

const FTDTowerStatsRow* UTDTowerData::FindStats(int32 LevelIndex) const
{
	return Levels.IsValidIndex(LevelIndex) ? Levels[LevelIndex].GetRow<FTDTowerStatsRow>(GetName()) : nullptr;
}
