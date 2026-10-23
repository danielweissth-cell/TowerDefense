#include "Core/TDGameplayTags.h"

namespace TDGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Enemy_Ground, "Enemy.Ground", "Walks along a road path.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Enemy_Air, "Enemy.Air", "Flies along an air route; not every tower can hit it.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Enemy_Armored, "Enemy.Armored", "Wears armor: resists physical damage.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Enemy_Boss, "Enemy.Boss", "Boss of an era, usually in the last wave.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Physical, "Damage.Physical", "Arrows, bolts, stones. Reduced by armor.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Magic, "Damage.Magic", "Spells. Armor does not reduce it.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Fire, "Damage.Fire", "Burning oil and tar, dragon fire.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Damage_Piercing, "Damage.Piercing", "Armor-piercing rounds. No enemy resists it (DECISIONS #96).");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Damage_Energy, "Damage.Energy", "Lasers, plasma and lightning of the future.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Slowed, "Status.Slowed", "Moves slower for a while.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Status_Burning, "Status.Burning", "Takes fire damage over time.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Tutorial_Event_TowerChosen, "Tutorial.Event.TowerChosen", "The player picked a tower in the build menu.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tutorial_Event_TowerBuilt, "Tutorial.Event.TowerBuilt", "A tower was built.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tutorial_Event_WaveStarted, "Tutorial.Event.WaveStarted", "A wave started.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Tutorial_Event_TowerSelected, "Tutorial.Event.TowerSelected", "The player tapped a built tower.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tutorial_Event_TowerUpgraded, "Tutorial.Event.TowerUpgraded", "A tower was upgraded.");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Tutorial_Pointer_Tower, "Tutorial.Pointer.Tower", "The tutorial arrow points at the first built tower.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Tutorial_Pointer_BuildMenu, "Tutorial.Pointer.BuildMenu", "The tutorial arrow points at the tower buttons.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Tutorial_Pointer_BuildConfirm, "Tutorial.Pointer.BuildConfirm", "The tutorial arrow points at the Build button.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Tutorial_Pointer_NextWave, "Tutorial.Pointer.NextWave", "The tutorial arrow points at the Next wave button.");
}
