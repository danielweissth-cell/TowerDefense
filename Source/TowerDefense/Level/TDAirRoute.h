#pragma once

#include "CoreMinimal.h"
#include "Level/TDPath.h"
#include "TDAirRoute.generated.h"

/**
 * Route of flying enemies (Enemy.Air): a spline placed at flight height, usually a shortcut over the map.
 * Does not block build grid cells (DECISIONS #66).
 */
UCLASS()
class TOWERDEFENSE_API ATDAirRoute : public ATDPath
{
	GENERATED_BODY()

public:
	virtual FGameplayTag GetTravelTag() const override;

	virtual bool BlocksBuildGrid() const override { return false; }
};
