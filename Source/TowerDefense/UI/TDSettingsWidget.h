#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Systems/TDSettingsSubsystem.h"
#include "TDSettingsWidget.generated.h"

class UButton;
class USlider;
class UTextBlock;

/**
 * Settings screen: language, music and effects volume, graphics quality. Opened over the main menu or the pause menu
 * by ATDHUD::ShowSettings and closed by Back. Changes apply at once; they are saved when the screen closes.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDSettingsWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UTDSettingsSubsystem* GetSettings() const;

	/** Updates every label and slider from the current settings. */
	void Refresh();

	UFUNCTION()
	void HandleLanguageClicked();

	UFUNCTION()
	void HandleGraphicsClicked();

	UFUNCTION()
	void HandleMusicChanged(float Value);

	UFUNCTION()
	void HandleEffectsChanged(float Value);

	UFUNCTION()
	void HandleBackClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> LanguageButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LanguageLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> MusicSlider;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> EffectsSlider;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> GraphicsButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GraphicsLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BackButton;

	/** {Language} argument. Pick the ST_UI entry UI.Settings.Language. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText LanguageFormat;

	/** Shown as the language while the game follows the device. Pick the ST_UI entry UI.Settings.LanguageDevice. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText DeviceLanguageText;

	/** {Quality} argument. Pick the ST_UI entry UI.Settings.Graphics. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText GraphicsFormat;

	/** Name of each quality preset. Pick the ST_UI entries UI.Settings.Quality*. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TMap<ETDGraphicsQuality, FText> QualityNames;
};
