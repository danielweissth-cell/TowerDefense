#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDDebugHUDWidget.generated.h"

class ATDGameState;
class UTextBlock;

/**
 * Temporary text HUD for prototyping (lives, gold). Replaced by the real HUD in Stage 6.
 * Only displays GameState events; holds no game logic.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDDebugHUDWidget : public UUserWidget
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

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LivesText;

	/** Lives label with a {Lives} argument. Pick the ST_UI entry UI.HUD.Lives. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText LivesFormat;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	/** Gold label with a {Gold} argument. Pick the ST_UI entry UI.HUD.Gold. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText GoldFormat;

private:
	TWeakObjectPtr<ATDGameState> ObservedGameState;
};
