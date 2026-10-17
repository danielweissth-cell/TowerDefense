#include "Data/TDEnemyData.h"

#include "Data/TDEnemyStatsRow.h"

const FTDEnemyStatsRow* UTDEnemyData::FindStats() const
{
	return StatsRow.GetRow<FTDEnemyStatsRow>(GetName());
}
