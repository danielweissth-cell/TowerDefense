#pragma once

#include "CoreMinimal.h"
#include "TDTargetingMode.generated.h"

/** Which enemy in range a tower attacks. The player switches it per tower. */
UENUM(BlueprintType)
enum class ETDTargetingMode : uint8
{
	/** Closest to the castle. */
	First,
	/** Farthest from the castle. */
	Last,
	/** Most current health. */
	Strongest,
	/** Nearest to the tower. */
	Closest
};
