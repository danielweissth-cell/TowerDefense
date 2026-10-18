#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "TDGameUserSettings.generated.h"

/**
 * Player settings saved on the device (GameUserSettings.ini): language and volumes.
 * Graphics quality uses the engine's own scalability settings of the base class.
 * Applied by UTDSettingsSubsystem.
 */
UCLASS()
class TOWERDEFENSE_API UTDGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	static UTDGameUserSettings* Get();

	/** Culture code (en, ru) chosen by the player; empty = follow the device language. */
	const FString& GetLanguage() const { return Language; }

	void SetLanguage(const FString& InLanguage) { Language = InLanguage; }

	float GetMusicVolume() const { return MusicVolume; }

	void SetMusicVolume(float Volume) { MusicVolume = FMath::Clamp(Volume, 0.0f, 1.0f); }

	float GetEffectsVolume() const { return EffectsVolume; }

	void SetEffectsVolume(float Volume) { EffectsVolume = FMath::Clamp(Volume, 0.0f, 1.0f); }

private:
	UPROPERTY(Config)
	FString Language;

	UPROPERTY(Config)
	float MusicVolume = 1.0f;

	UPROPERTY(Config)
	float EffectsVolume = 1.0f;
};
