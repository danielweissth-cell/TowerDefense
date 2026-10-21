#pragma once

#include "CoreMinimal.h"
#include "Towers/TDTowerPart.h"
#include "TDTowerLevelLook.generated.h"

/** How a tower looks at one level: body parts stacked bottom to top, each standing on the previous one. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDTowerLevelLook
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TArray<FTDTowerPart> Parts;
};
