#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TDDebugMenuData.generated.h"

/** One button of the debug menu: runs a console command (usually a UTDCheatManager cheat). */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDDebugMenuEntry
{
	GENERATED_BODY()

	/** Developer-only text, not localized (DECISIONS #67). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Debug")
	FString Label;

	/** Console command with arguments, for example "TDAddGold 100". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Debug")
	FString Command;
};

/** One tab of the debug menu. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDDebugMenuSection
{
	GENERATED_BODY()

	/** Developer-only text, not localized (DECISIONS #67). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Debug")
	FString Title;

	/** Adds "+1" and "+5" spawn buttons for every enemy in UTDCheatManager::DebugEnemies before the entries. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Debug")
	bool bAddEnemySpawnButtons = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Debug")
	TArray<FTDDebugMenuEntry> Entries;
};

/** Tabs and buttons of the in-game debug menu (DECISIONS #67). Not available in Shipping builds. */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDDebugMenuData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Debug")
	TArray<FTDDebugMenuSection> Sections;
};
