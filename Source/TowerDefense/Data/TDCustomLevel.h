#pragma once

#include "CoreMinimal.h"
#include "Data/TDWaveTypes.h"
#include "TDCustomLevel.generated.h"

class UTDEraData;

/** One road of a player-made level: a chain of neighboring cells from the board edge to the headquarters. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDCustomRoad
{
	GENERATED_BODY()

	/** In order: the first cell lies on the board edge, the last one next to the headquarters. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FIntPoint> Cells;
};

/** A decoration the player put on a cell (a house, a hangar...). It blocks the cell like on the campaign maps. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDCustomProp
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FIntPoint Cell = FIntPoint::ZeroValue;

	/** Which decoration of the era's set. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FName PropId;

	/** Turned by this many quarter turns (0-3). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0", ClampMax = "3"))
	int32 QuarterTurns = 0;
};

/** A level made by the player in the level editor and kept in a save slot on the device. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDCustomLevel
{
	GENERATED_BODY()

	/** True if the slot holds a level (an empty slot has no era). */
	bool IsUsed() const { return Era != nullptr; }

	/** Typed by the player; empty = the menu shows a numbered default name. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FText Name;

	/** Board size in cells: X toward the headquarters end, Y across (one of the sizes in Project Settings > TD). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FIntPoint GridSize = FIntPoint(20, 12);

	/** Look of the ground and decorations, the towers and the enemies the level uses. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UTDEraData> Era;

	/** One or two roads; they may join on the way. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FTDCustomRoad> Roads;

	/** Cell of the headquarters the roads lead to. FIntPoint::NoneValue = not placed yet. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FIntPoint HeadquartersCell = FIntPoint::NoneValue;

	/** The headquarters is turned by this many quarter turns (0-3). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0", ClampMax = "3"))
	int32 HeadquartersQuarterTurns = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FTDCustomProp> Props;

	/** Same waves as on the campaign levels; PathId picks the road by its index ("0", "1"). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FTDWave> Waves;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0"))
	int32 StartingGold = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "1"))
	int32 StartingLives = 1;
};
