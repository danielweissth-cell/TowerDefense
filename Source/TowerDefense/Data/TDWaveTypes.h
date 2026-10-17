#pragma once

#include "CoreMinimal.h"
#include "TDWaveTypes.generated.h"

class UTDEnemyData;

/** A batch of identical enemies inside a wave. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDWaveGroup
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Wave")
	TObjectPtr<UTDEnemyData> Enemy;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Wave", meta = (ClampMin = "1"))
	int32 Count = 1;

	/** Seconds between two enemies of the group. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Wave", meta = (ClampMin = "0"))
	float SpawnInterval = 1.0f;

	/** Seconds after the wave start before the first enemy of the group appears. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Wave", meta = (ClampMin = "0"))
	float StartDelay = 0.0f;

	/** ATDPath::PathId of the route. Empty = any route that fits the enemy (road or air, DECISIONS #66). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Wave")
	FName PathId;
};

/** One wave: groups run in parallel, each with its own delay (DECISIONS #61). */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDWave
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Wave")
	TArray<FTDWaveGroup> Groups;
};
