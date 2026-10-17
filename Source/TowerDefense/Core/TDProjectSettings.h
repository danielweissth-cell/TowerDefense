#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "TDProjectSettings.generated.h"

/** Project-wide settings shared by all levels. Edit in Project Settings -> Game -> TD. */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "TD"))
class TOWERDEFENSE_API UTDProjectSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	/** Side of one build grid cell, cm (DECISIONS #54). */
	UPROPERTY(Config, EditAnywhere, Category = "Build Grid", meta = (ClampMin = "50"))
	float GridCellSize = 200.0f;
};
