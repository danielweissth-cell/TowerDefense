#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDTutorialSubsystem.generated.h"

class ATDTowerBase;
class UTDTutorialData;
struct FTDTutorialStep;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTDOnTutorialChanged);

/**
 * Runs the level's tutorial (DECISIONS #80): shows its steps in order and completes a step when its game event
 * happens. An event that already happened completes its step at once (the player may act before the hint).
 * Finished or skipped tutorials are saved in the progress and not shown again.
 */
UCLASS()
class TOWERDEFENSE_API UTDTutorialSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	/** The step shown now, nullptr when no tutorial runs. */
	const FTDTutorialStep* GetCurrentStep() const;

	bool IsLastStep() const;

	/** The player tapped Next on a step without a completing event. */
	void ContinueStep();

	/** Ends the tutorial for good, as if finished. */
	void Skip();

	/** Debug: starts the level's tutorial from the first step, even if it was finished. */
	void Restart();

	/** Debug: shows the step with this index (0 = first). */
	void JumpToStep(int32 StepIndex);

	/** Records a game event (Tutorial.Event.*) and completes the current step if it waits for it. */
	void NotifyEvent(FGameplayTag Event);

	/** Broadcast when the shown step changes or the tutorial ends. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Tutorial")
	FTDOnTutorialChanged OnTutorialChanged;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	/** Shows the step with this index, skipping steps whose events already happened; finishes past the last. */
	void ShowStep(int32 StepIndex);

	void Finish();

	UFUNCTION()
	void HandleBuildStateChanged();

	UFUNCTION()
	void HandleTowerSelectionChanged();

	void HandleTowerBuilt(ATDTowerBase* Tower);

	void HandleTowerUpgraded(ATDTowerBase* Tower);

	void HandleWaveStarted(int32 WaveIndex);

	UPROPERTY(Transient)
	TObjectPtr<UTDTutorialData> Tutorial;

	/** Index of the shown step, INDEX_NONE when no tutorial runs. */
	int32 CurrentStepIndex = INDEX_NONE;

	FGameplayTagContainer OccurredEvents;
};
