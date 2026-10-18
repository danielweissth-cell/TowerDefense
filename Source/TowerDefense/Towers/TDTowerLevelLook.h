#pragma once

#include "CoreMinimal.h"
#include "TDTowerLevelLook.generated.h"

class UStaticMesh;

/** How a tower looks at one level: body parts stacked bottom to top, each standing on the previous one. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDTowerLevelLook
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TArray<TObjectPtr<UStaticMesh>> BodyParts;
};
