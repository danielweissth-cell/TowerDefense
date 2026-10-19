#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "TDTutorialData.generated.h"

/** One hint of a tutorial. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDTutorialStep
{
	GENERATED_BODY()

	/** Hint text. Pick an ST_Tutorial entry. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tutorial")
	FText Message;

	/** Game event that completes the step. Empty: the player taps Next. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tutorial", meta = (Categories = "Tutorial.Event"))
	FGameplayTag CompleteOn;

	/**
	 * What the arrow points at: Tutorial.Pointer.Tower, or a HUD widget mapped to the tag in WBP_TutorialHint.
	 * Empty = no arrow.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tutorial", meta = (Categories = "Tutorial.Pointer"))
	FGameplayTag Pointer;
};

/** Hints shown in order the first time a level is played (DECISIONS #80). Set on the level (UTDLevelData). */
UCLASS(BlueprintType)
class TOWERDEFENSE_API UTDTutorialData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Tutorial")
	TArray<FTDTutorialStep> Steps;
};
