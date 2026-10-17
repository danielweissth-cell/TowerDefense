#pragma once

#include "CoreMinimal.h"
#include "GameFramework/WorldSettings.h"
#include "TDWorldSettings.generated.h"

class UTDLevelData;

/** Per-map settings. Selected as the project's World Settings class in DefaultEngine.ini. */
UCLASS()
class TOWERDEFENSE_API ATDWorldSettings : public AWorldSettings
{
	GENERATED_BODY()

public:
	UTDLevelData* GetLevelData() const { return LevelData; }

protected:
	/** Starting lives and other settings of the level on this map. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "TD|Level")
	TObjectPtr<UTDLevelData> LevelData;
};
