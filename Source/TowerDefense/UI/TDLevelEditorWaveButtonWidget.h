#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorWaveButtonWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDLevelEditorEnemyChipWidget;
class UTextBlock;
struct FTDWave;

DECLARE_DELEGATE_OneParam(FTDOnWaveClicked, int32 /*WaveIndex*/);

/** One wave in the wave list of the level editor: its number and its enemies; a click opens it. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorWaveButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Shows the wave; the open wave shows as the pressed (disabled) button. */
	void SetWave(int32 InWaveIndex, const FTDWave& Wave, bool bSelected);

	FTDOnWaveClicked OnWaveClicked;

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NumberText;

	/** Gets a ChipClass chip per group of the wave. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> ChipList;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorEnemyChipWidget> ChipClass;

private:
	int32 WaveIndex = INDEX_NONE;
};
