#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDWaveControlWidget.generated.h"

class ATDGameState;
class UButton;
class UTextBlock;
class UWidget;
enum class ETDMatchResult : uint8;

/** Countdown to the next wave and the button that calls it early (DECISIONS #60). Hidden while it cannot be used. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDWaveControlWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HandleWaveChanged(int32 CurrentWave, int32 TotalWaves);

	UFUNCTION()
	void HandleCountdownChanged(int32 SecondsLeft);

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	UFUNCTION()
	void HandleNextWaveClicked();

	/** Shows or hides the widget and updates the countdown and the bonus on the button. */
	void Refresh();

protected:
	/** The countdown with its icon; hidden while no countdown runs. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> CountdownRow;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountdownText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NextWaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> NextWaveLabel;

	/** {Seconds} argument. Pick the ST_UI entry UI.Wave.Countdown. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText CountdownFormat;

	/** Button label without a bonus (first wave). Pick the ST_UI entry UI.Wave.Call. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText NextWaveText;

	/** Button label with a {Gold} bonus. Pick the ST_UI entry UI.Wave.CallWithBonus. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText NextWaveWithBonusFormat;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
