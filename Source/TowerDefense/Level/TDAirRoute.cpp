#include "Level/TDAirRoute.h"

#include "Core/TDGameplayTags.h"

FGameplayTag ATDAirRoute::GetTravelTag() const
{
	return TDGameplayTags::Enemy_Air;
}
