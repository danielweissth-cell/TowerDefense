#pragma once

#include "CoreMinimal.h"
#include "Data/TDCustomLevel.h"
#include "GameFramework/SaveGame.h"
#include "TDCustomLevelsSaveGame.generated.h"

/** The player's own levels, one per slot. Bump CurrentVersion and migrate in UTDCustomLevelSubsystem on layout changes. */
UCLASS()
class TOWERDEFENSE_API UTDCustomLevelsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentVersion = 2;

	UPROPERTY()
	int32 Version = CurrentVersion;

	/** Index = slot. An unused slot holds an empty level (no era). */
	UPROPERTY()
	TArray<FTDCustomLevel> Levels;
};
