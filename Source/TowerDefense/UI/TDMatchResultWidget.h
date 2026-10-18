#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMatchResultWidget.generated.h"

class UButton;
class UTextBlock;
enum class ETDMatchResult : uint8;

/** Victory / defeat screen shown by ATDHUD when the match ends. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDMatchResultWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetResult(ETDMatchResult Result);

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleRestartClicked();

	UFUNCTION()
	void HandleMainMenuClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> MainMenuButton;

	/** Pick the ST_UI entry UI.Result.Victory. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText VictoryText;

	/** Pick the ST_UI entry UI.Result.Defeat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DefeatText;
};
