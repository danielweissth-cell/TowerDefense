#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDMatchResultWidget.generated.h"

class UButton;
class UTDStarsWidget;
class UTextBlock;
enum class ETDMatchResult : uint8;

/** Victory / defeat screen shown by ATDHUD when the match ends. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDMatchResultWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Shows the result; stars and the next level button only on victory. */
	void SetResult(ETDMatchResult Result, int32 Stars);

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleRestartClicked();

	UFUNCTION()
	void HandleNextLevelClicked();

	UFUNCTION()
	void HandleMainMenuClicked();

	UFUNCTION()
	void HandleBackToEditorClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTDStarsWidget> Stars;

	/** Shown after a victory when the next level exists. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NextLevelButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RestartButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> MainMenuButton;

	/** Holds BackToEditorButton; shown only for a test play started by the level editor. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> BackToEditorPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackToEditorButton;

	/** Pick the ST_UI entry UI.Result.Victory. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText VictoryText;

	/** Pick the ST_UI entry UI.Result.Defeat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DefeatText;
};
