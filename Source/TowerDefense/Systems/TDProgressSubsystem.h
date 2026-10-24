#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TDProgressSubsystem.generated.h"

class UTDEraData;
class UTDLevelData;
class UTDProgressSaveGame;
class UTDTutorialData;

DECLARE_MULTICAST_DELEGATE(FTDOnProgressChanged);

/**
 * Player progress across eras and levels (DECISIONS #77): best stars per level and which levels are open.
 * A level opens when the previous one of its era is won; the first level of an era opens when the previous era
 * is finished. Saved to the "Progress" slot after every change.
 */
UCLASS()
class TOWERDEFENSE_API UTDProgressSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** All eras in order, from Project Settings > TD. */
	const TArray<TObjectPtr<UTDEraData>>& GetEras() const { return Eras; }

	/** The era a level belongs to, nullptr if it is in none (L_Prototype). */
	UTDEraData* FindEraOfLevel(const UTDLevelData* Level) const;

	/** Best stars of a level, 0 if it was never won. */
	int32 GetLevelStars(const UTDLevelData* Level) const;

	bool IsLevelWon(const UTDLevelData* Level) const;

	bool IsLevelUnlocked(const UTDLevelData* Level) const;

	/** The level after this one (next in its era, or the first of the next era), nullptr after the last. */
	UTDLevelData* GetNextLevel(const UTDLevelData* Level) const;

	/** Records a victory of a campaign level (others are ignored). Keeps the best stars and saves. */
	void RecordVictory(const UTDLevelData* Level, int32 Stars);

	/** Debug: marks every level as won (without stars) so all are open. */
	void UnlockAll();

	/** Debug: sets the stars of a level (0 = not won). */
	void SetLevelStars(const UTDLevelData* Level, int32 Stars);

	/** Debug: forgets all progress. */
	void ResetProgress();

	bool IsTutorialCompleted(const UTDTutorialData* Tutorial) const;

	/** Remembers that the tutorial was finished or skipped, so it is not shown again. */
	void MarkTutorialCompleted(const UTDTutorialData* Tutorial);

	/** Debug: shows the tutorial again next time. */
	void ForgetTutorial(const UTDTutorialData* Tutorial);

	/** Debug: a readable list of every level with its state. */
	FString DescribeProgress() const;

	/** Broadcast after any progress change. */
	FTDOnProgressChanged OnProgressChanged;

private:
	void LoadProgress();

	void SaveProgress();

	/** Era index and level index of a level, false if it is in no era. */
	bool FindLevel(const UTDLevelData* Level, int32& OutEraIndex, int32& OutLevelIndex) const;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UTDEraData>> Eras;

	UPROPERTY(Transient)
	TObjectPtr<UTDProgressSaveGame> Progress;
};
