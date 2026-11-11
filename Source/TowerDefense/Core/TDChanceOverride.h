#pragma once

#include "CoreMinimal.h"

/** Debug override of a random chance (cheats such as TDEvasion and TDSecretBoss). */
enum class ETDChanceOverride : uint8
{
	/** The chance from the data. */
	Normal,
	/** The event always happens. */
	Always,
	/** The event never happens. */
	Never
};

namespace TDChanceOverride
{
	/** Applies the override to a chance (0..1). */
	inline float Apply(ETDChanceOverride Override, float Chance)
	{
		switch (Override)
		{
		case ETDChanceOverride::Always:
			return 1.0f;
		case ETDChanceOverride::Never:
			return 0.0f;
		case ETDChanceOverride::Normal:
			break;
		}
		return Chance;
	}

	/** Reads "always", "never" or "normal"; false for anything else. */
	inline bool Parse(const FString& Mode, ETDChanceOverride& OutOverride)
	{
		if (Mode.Equals(TEXT("always"), ESearchCase::IgnoreCase))
		{
			OutOverride = ETDChanceOverride::Always;
			return true;
		}
		if (Mode.Equals(TEXT("never"), ESearchCase::IgnoreCase))
		{
			OutOverride = ETDChanceOverride::Never;
			return true;
		}
		if (Mode.Equals(TEXT("normal"), ESearchCase::IgnoreCase))
		{
			OutOverride = ETDChanceOverride::Normal;
			return true;
		}
		return false;
	}
}
