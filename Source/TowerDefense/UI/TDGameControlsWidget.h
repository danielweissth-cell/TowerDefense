#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDGameControlsWidget.generated.h"

class ATDGameState;
class UButton;
class UTextBlock;
enum class ETDMatchResult : uint8;

/** Pause and game speed buttons of the HUD. Hidden after the match ends. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDGameControlsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HandleGameSpeedChanged(float GameSpeed);

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	UFUNCTION()
	void HandlePauseClicked();

	UFUNCTION()
	void HandleSpeedClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> PauseButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SpeedButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SpeedLabel;

	/** {Speed} argument. Pick the ST_UI entry UI.HUD.Speed. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText SpeedFormat;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
