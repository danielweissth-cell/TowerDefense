#pragma once

#include "CoreMinimal.h"
#include "Data/TDCustomLevel.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDLevelEditorSubsystem.generated.h"

class AActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTDOnLevelEditorChanged);

/** What a tap on the board does in the level editor. */
UENUM(BlueprintType)
enum class ETDLevelEditorTool : uint8
{
	/** Grows the active road from the board edge, or shortens it by a tap on its last cell. */
	Road,
	/** Puts the headquarters on a free cell. */
	Headquarters
};

/**
 * The level editor on the custom level map: a working copy of the level of the slot being edited, the tool in use,
 * taps on the board, and the rebuilt map after every change. Active only when UTDCustomLevelSubsystem::IsEditing.
 */
UCLASS()
class TOWERDEFENSE_API UTDLevelEditorSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	bool IsActive() const { return bIsActive; }

	const FTDCustomLevel& GetLevel() const { return Level; }

	ETDLevelEditorTool GetTool() const { return Tool; }

	void SetTool(ETDLevelEditorTool NewTool);

	/** Road the Road tool draws: 0 or 1. */
	int32 GetActiveRoad() const { return ActiveRoad; }

	void SetActiveRoad(int32 RoadIndex);

	/** Applies the tool to a cell. On a tap that changes nothing, LastHint tells why (Editor.Hint.*). */
	void TapCell(const FIntPoint& Cell);

	/** Editor.Hint.* of the last tap that changed nothing; empty after a change. */
	const FGameplayTag& GetLastHint() const { return LastHint; }

	/** Editor.Problem.* of the level as it is now. */
	FGameplayTagContainer GetProblems() const;

	/** True if the working copy differs from the saved slot. */
	bool IsDirty() const { return bIsDirty; }

	void Save();

	/** Saves and plays the level (only when it has no problems). */
	void TestPlay();

	/** Saves and goes back to the main menu. */
	void Exit();

	/** Broadcast after any change of the level, the tool or the hint. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Level Editor")
	FTDOnLevelEditorChanged OnEditorChanged;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	/** Road tool: returns the hint when the tap changes nothing. */
	FGameplayTag TapRoad(const FIntPoint& Cell);

	FGameplayTag TapHeadquarters(const FIntPoint& Cell);

	/** Replaces the map with one built from the working copy and lets the build grid see it. */
	void Rebuild();

	/** Records the change and rebuilds. */
	void MarkChanged();

	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> SpawnedActors;

	FTDCustomLevel Level;

	FGameplayTag LastHint;

	int32 Slot = INDEX_NONE;

	int32 ActiveRoad = 0;

	ETDLevelEditorTool Tool = ETDLevelEditorTool::Road;

	bool bIsActive = false;

	bool bIsDirty = false;
};
