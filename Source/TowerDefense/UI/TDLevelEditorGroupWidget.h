#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorGroupWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDEnemyData;
class UTDLevelEditorEnemyButtonWidget;
class UTDLevelEditorSubsystem;
class UTextBlock;

/** One enemy group of the open wave in the level editor: enemy, count, interval, start delay, road, remove. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorGroupWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Shows group GroupIndex of wave WaveIndex as it is in the editor now. */
	void SetGroup(int32 InWaveIndex, int32 InGroupIndex);

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleCountMinusClicked();

	UFUNCTION()
	void HandleCountPlusClicked();

	UFUNCTION()
	void HandleIntervalClicked();

	UFUNCTION()
	void HandleDelayMinusClicked();

	UFUNCTION()
	void HandleDelayPlusClicked();

	UFUNCTION()
	void HandleRoadClicked();

	UFUNCTION()
	void HandleRemoveClicked();

	void HandleEnemyClicked(UTDEnemyData* Enemy);

	UTDLevelEditorSubsystem* GetEditor() const;

protected:
	/** Gets an EnemyButtonClass button per enemy of the era. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> EnemyList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> EnemyNameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CountMinusButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CountPlusButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> IntervalButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> IntervalText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> DelayText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DelayMinusButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> DelayPlusButton;

	/** Hidden while the level has one road. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> RoadPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RoadButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> RoadText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RemoveButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorEnemyButtonWidget> EnemyButtonClass;

	/** Names of the CustomLevelSpawnIntervals, in their order. Pick the ST_UI entries UI.Editor.Interval*. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TArray<FText> IntervalTexts;

	/** Start delay with a {Seconds} argument. Pick the ST_UI entry UI.Editor.DelayFormat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DelayFormat;

	/** Shown for a group that takes any road. Pick the ST_UI entry UI.Editor.RoadAny. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText RoadAnyText;

	/** Road with a {Number} argument. Pick the ST_UI entry UI.Editor.RoadFormat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText RoadFormat;

private:
	int32 WaveIndex = INDEX_NONE;

	int32 GroupIndex = INDEX_NONE;
};
