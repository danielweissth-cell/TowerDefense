#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDResourceBarWidget.generated.h"

class ATDGameState;
class UTextBlock;

/** Top bar of the HUD: lives, gold and wave number. Follows ATDGameState events. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDResourceBarWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HandleLivesChanged(int32 Lives);

	UFUNCTION()
	void HandleGoldChanged(int32 Gold);

	UFUNCTION()
	void HandleWaveChanged(int32 CurrentWave, int32 TotalWaves);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LivesText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WaveText;

	/** {Lives} argument. Pick the ST_UI entry UI.HUD.Lives. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText LivesFormat;

	/** {Gold} argument. Pick the ST_UI entry UI.HUD.Gold. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText GoldFormat;

	/** {Current} and {Total} arguments. Pick the ST_UI entry UI.HUD.Wave. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText WaveFormat;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
