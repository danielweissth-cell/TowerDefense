#pragma once

#include "CoreMinimal.h"
#include "Data/TDCustomLevel.h"
#include "Engine/World.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TDCustomLevelSubsystem.generated.h"

class UTDCustomLevelsSaveGame;
class UTDEraData;
class UTDLevelData;

DECLARE_MULTICAST_DELEGATE(FTDOnCustomLevelsChanged);

/**
 * The player's own levels (level editor): a fixed number of save slots on the device, saved to the "CustomLevels"
 * slot after every change. The editor opens once every campaign level is won.
 */
UCLASS()
class TOWERDEFENSE_API UTDCustomLevelSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	virtual void Deinitialize() override;

	/** Number of slots, from Project Settings > TD. */
	int32 GetSlotCount() const;

	/** Level in a slot, nullptr for a slot index out of range. An unused slot gives an empty level. */
	const FTDCustomLevel* GetLevel(int32 Slot) const;

	bool IsSlotUsed(int32 Slot) const;

	/**
	 * Starts a new level of an era in a slot (replacing what was there). Gold and lives come from the era's first
	 * level. Returns false for a bad slot or era.
	 */
	bool CreateLevel(int32 Slot, UTDEraData* Era);

	/** Stores a level in a slot and saves. */
	bool SaveLevel(int32 Slot, const FTDCustomLevel& Level);

	/** Empties a slot and saves. */
	void DeleteLevel(int32 Slot);

	/** Opens the custom level map with the level of a slot. Returns false for an unused slot or no map in the settings. */
	bool PlayLevel(int32 Slot);

	/** Opens the level of a slot in the level editor (the custom level map with the editor game mode). */
	bool EditLevel(int32 Slot);

	/** True while the custom level map is open in the level editor rather than for play. */
	bool IsEditing() const { return bIsEditing; }

	/** Slot the custom level map shows, INDEX_NONE before any. */
	int32 GetPlayingSlot() const { return PlayingSlot; }

	/** Era of the level data built for the custom level being played, nullptr for any other level. */
	UTDEraData* FindEraOfRuntimeLevel(const UTDLevelData* LevelData) const;

	/** True when every level of every era is won. */
	bool IsEditorUnlocked() const;

	/** Debug: a readable list of the slots. */
	FString DescribeSlots() const;

	/** Broadcast after any slot change. */
	FTDOnCustomLevelsChanged OnCustomLevelsChanged;

private:
	/** Gives a custom level map the level data of the slot being played, before the game mode reads it. */
	void HandlePostWorldInitialization(UWorld* World, const UWorld::InitializationValues Values);

	/** Builds the roads, tiles and headquarters once the map's actors exist, before the world begins play. */
	void HandleWorldInitializedActors(const FActorsInitializedParams& Params);

	/** True for a game world of this game instance that is the custom level map. */
	bool IsCustomLevelWorld(const UWorld* World) const;

	void LoadLevels();

	void SaveLevels();

	UPROPERTY(Transient)
	TObjectPtr<UTDCustomLevelsSaveGame> SaveGame;

	/** Level data built for the level being played; kept for restarts of the same level. */
	UPROPERTY(Transient)
	TObjectPtr<UTDLevelData> RuntimeLevelData;

	/** Slot the custom level map is built from. */
	int32 PlayingSlot = INDEX_NONE;

	bool bIsEditing = false;

	FDelegateHandle PostWorldInitializationHandle;
	FDelegateHandle WorldInitializedActorsHandle;
};
