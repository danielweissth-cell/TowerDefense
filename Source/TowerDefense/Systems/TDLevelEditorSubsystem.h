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
	/** Starts the active road on the board edge and grows it in straight lines (the eraser shortens it). */
	Road,
	/** Puts the headquarters on a free cell; a tap on the headquarters turns it. */
	Headquarters,
	/** Puts the selected decoration on a free cell; a tap on the same decoration turns it, on another replaces it. */
	Prop,
	/** Removes a decoration, the headquarters, or a road from the tapped cell to its end. */
	Eraser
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

	/** Decoration the Prop tool puts (an id of the era's set). */
	const FName& GetSelectedProp() const { return SelectedProp; }

	/** Selects a decoration of the era's set and the Prop tool. */
	void SelectProp(const FName& PropId);

	/** Sets the name typed by the player (trimmed, cut to CustomLevelNameMaxLength). */
	void SetLevelName(const FText& NewName);

	/** Changes the starting gold by Steps steps of CustomLevelGoldStep, within the allowed range. */
	void ChangeStartingGold(int32 Steps);

	/** Changes the starting lives by Steps, within the allowed range. */
	void ChangeStartingLives(int32 Steps);

	/** Road cells, decorations and the headquarters a change to this board size would remove. */
	int32 CountResizeLoss(const FIntPoint& NewSize) const;

	/** Changes the board size; what falls outside is removed. */
	void ResizeBoard(const FIntPoint& NewSize);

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

	FGameplayTag TapProp(const FIntPoint& Cell);

	FGameplayTag TapEraser(const FIntPoint& Cell);

	/** Replaces the map with one built from the working copy and lets the build grid see it. */
	void Rebuild();

	/** Records a change of the board and rebuilds the map. */
	void MarkChanged();

	/** Records a change that does not show on the map (name, gold, lives). */
	void MarkSettingsChanged();

	UPROPERTY(Transient)
	TArray<TObjectPtr<AActor>> SpawnedActors;

	FTDCustomLevel Level;

	FGameplayTag LastHint;

	FName SelectedProp;

	int32 Slot = INDEX_NONE;

	int32 ActiveRoad = 0;

	ETDLevelEditorTool Tool = ETDLevelEditorTool::Road;

	bool bIsActive = false;

	bool bIsDirty = false;
};
