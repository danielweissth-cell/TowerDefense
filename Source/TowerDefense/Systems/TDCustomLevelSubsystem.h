#pragma once

#include "CoreMinimal.h"
#include "Data/TDCustomLevel.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TDCustomLevelSubsystem.generated.h"

class UTDCustomLevelsSaveGame;
class UTDEraData;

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

	/** True when every level of every era is won. */
	bool IsEditorUnlocked() const;

	/** Debug: a readable list of the slots. */
	FString DescribeSlots() const;

	/** Broadcast after any slot change. */
	FTDOnCustomLevelsChanged OnCustomLevelsChanged;

private:
	void LoadLevels();

	void SaveLevels();

	UPROPERTY(Transient)
	TObjectPtr<UTDCustomLevelsSaveGame> SaveGame;
};
