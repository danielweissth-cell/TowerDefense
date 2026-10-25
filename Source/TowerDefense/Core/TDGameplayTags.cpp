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

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Problem_NoHeadquarters, "Editor.Problem.NoHeadquarters", "The level has no headquarters yet.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Problem_NoRoad, "Editor.Problem.NoRoad", "The level has no road yet.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Problem_RoadNotConnected, "Editor.Problem.RoadNotConnected", "A road does not reach the headquarters or another road that does.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Problem_RoadNotFromEdge, "Editor.Problem.RoadNotFromEdge", "A road does not start on the board edge (after a resize).");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Problem_NoWaves, "Editor.Problem.NoWaves", "The level has no waves.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Problem_EmptyWave, "Editor.Problem.EmptyWave", "A wave has no enemy groups.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Hint_StartAtEdge, "Editor.Hint.StartAtEdge", "A road starts on a cell at the board edge.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Hint_CellTaken, "Editor.Hint.CellTaken", "The cell is taken by a road, the headquarters or a decoration.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Hint_NotNextToRoad, "Editor.Hint.NotNextToRoad", "A road grows only in a straight line from its last cell.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Hint_RoadFinished, "Editor.Hint.RoadFinished", "The road already reaches the headquarters or the other road.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Hint_FirstRoadFirst, "Editor.Hint.FirstRoadFirst", "The second road needs the first one.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Editor_Hint_NothingToErase, "Editor.Hint.NothingToErase", "The eraser touched a free cell.");
}
