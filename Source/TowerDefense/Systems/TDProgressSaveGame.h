#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "TDProgressSaveGame.generated.h"

/** Saved player progress. Bump CurrentVersion and migrate in UTDProgressSubsystem when the layout changes. */
UCLASS()
class TOWERDEFENSE_API UTDProgressSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentVersion = 1;

	UPROPERTY()
	int32 Version = CurrentVersion;

	/** Best stars per won level, keyed by the level data asset name. A level in the map counts as won. */
	UPROPERTY()
	TMap<FName, int32> LevelStars;
};
