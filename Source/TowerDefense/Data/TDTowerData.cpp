#include "Data/TDTowerData.h"

#include "Data/TDTowerStatsRow.h"

const FTDTowerStatsRow* UTDTowerData::FindStats() const
{
	return StatsRow.GetRow<FTDTowerStatsRow>(GetName());
}
