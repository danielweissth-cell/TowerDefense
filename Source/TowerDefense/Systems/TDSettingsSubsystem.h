#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TDSettingsSubsystem.generated.h"

class UWorld;

/** Graphics presets offered to the player; the value is the engine scalability level. */
UENUM(BlueprintType)
enum class ETDGraphicsQuality : uint8
{
	Low = 0,
	Medium = 1,
	High = 2
};

DECLARE_MULTICAST_DELEGATE(FTDOnSettingsChanged);

/**
 * Applies and saves the player settings of UTDGameUserSettings: language (DECISIONS #75), music and effects volume,
 * graphics quality. Applies them at startup and after every map load, saves them when the app is sent to the background.
 * The settings screen calls the setters.
 */
UCLASS()
class TOWERDEFENSE_API UTDSettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Culture codes the game is translated to (en, ru). */
	TArray<FString> GetAvailableLanguages() const;

	/** Chosen culture code; empty = follow the device language. */
	FString GetLanguage() const;

	void SetLanguage(const FString& Language);

	float GetMusicVolume() const;

	void SetMusicVolume(float Volume);

	float GetEffectsVolume() const;

	void SetEffectsVolume(float Volume);

	ETDGraphicsQuality GetGraphicsQuality() const;

	void SetGraphicsQuality(ETDGraphicsQuality Quality);

	/** Limits the frame rate for menus (low) or gameplay. Not applied in the editor, only logged. */
	void ApplyFrameRateLimit(bool bInMenu) const;

	/** Writes the settings to disk (the setters change them only in memory, so dragging a slider stays cheap). */
	void SaveSettings();

	/** Broadcast after any setting changes. */
	FTDOnSettingsChanged OnSettingsChanged;

private:
	void ApplyLanguage() const;

	void ApplyVolumes() const;

	void HandlePostLoadMap(UWorld* LoadedWorld);

	/** The app goes to the background: settings must be on disk, iOS may close it without notice. */
	void HandleApplicationWillDeactivate();

	FDelegateHandle PostLoadMapHandle;

	FDelegateHandle DeactivateHandle;
};
