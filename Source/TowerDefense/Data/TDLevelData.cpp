#include "Data/TDLevelData.h"

namespace TDLevel
{
	constexpr int32 MaxStars = 3;
}

int32 UTDLevelData::GetStarsForLives(int32 LivesLeft) const
{
	if (LivesLeft >= ThreeStarMinLives)
	{
		return TDLevel::MaxStars;
	}
	return LivesLeft >= TwoStarMinLives ? TDLevel::MaxStars - 1 : 1;
}
