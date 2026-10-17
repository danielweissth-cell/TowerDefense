#pragma once

#include "NativeGameplayTags.h"

/** Native gameplay tags of the project (DECISIONS #52). Add new tags here, not in the editor. */
namespace TDGameplayTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Ground);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Air);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Armored);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Boss);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Physical);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Magic);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Fire);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Slowed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Burning);
}
