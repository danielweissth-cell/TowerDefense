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
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Piercing);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Damage_Energy);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Slowed);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Status_Burning);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Event_TowerChosen);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Event_TowerBuilt);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Event_WaveStarted);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Event_TowerSelected);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Event_TowerUpgraded);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Pointer_Tower);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Pointer_BuildMenu);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Pointer_BuildConfirm);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tutorial_Pointer_NextWave);

	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Problem_NoHeadquarters);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Problem_NoRoad);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Problem_RoadNotConnected);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Problem_RoadNotFromEdge);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Problem_NoWaves);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Problem_EmptyWave);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Hint_StartAtEdge);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Hint_CellTaken);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Hint_NotNextToRoad);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Hint_RoadFinished);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Hint_FirstRoadFirst);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Editor_Hint_NothingToErase);
}
