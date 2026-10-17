#include "Core/TDGameplayTags.h"

namespace TDGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Enemy_Ground, "Enemy.Ground", "Walks along a road path.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Enemy_Air, "Enemy.Air", "Flies along an air route; not every tower can hit it.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Physical, "Damage.Physical", "Arrows, bolts, stones. Reduced by armor.");
}
