#include "Systems/TDSettingsSubsystem.h"

#include "Core/TDGameUserSettings.h"
#include "Core/TDProjectSettings.h"
#include "Engine/World.h"
#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Internationalization/TextLocalizationManager.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CoreDelegates.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundMix.h"
#include "TowerDefense.h"
#include "UObject/UObjectGlobals.h"

namespace TDSettings
{
	/** Used when the device language is not one the game is translated to. */
	const TCHAR* FallbackLanguage = TEXT("en");
}

void UTDSettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	ApplyLanguage();
	PostLoadMapHandle = FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::HandlePostLoadMap);
	DeactivateHandle =
		FCoreDelegates::ApplicationWillDeactivateDelegate.AddUObject(this, &ThisClass::HandleApplicationWillDeactivate);
}

void UTDSettingsSubsystem::Deinitialize()
{
	FCoreUObjectDelegates::PostLoadMapWithWorld.Remove(PostLoadMapHandle);
	FCoreDelegates::ApplicationWillDeactivateDelegate.Remove(DeactivateHandle);
	Super::Deinitialize();
}

TArray<FString> UTDSettingsSubsystem::GetAvailableLanguages() const
{
	TArray<FString> Languages = FTextLocalizationManager::Get().GetLocalizedCultureNames(ELocalizationLoadFlags::Game);
	Languages.Sort();
	return Languages;
}

FString UTDSettingsSubsystem::GetLanguage() const
{
	const UTDGameUserSettings* Settings = UTDGameUserSettings::Get();
	return Settings ? Settings->GetLanguage() : FString();
}

void UTDSettingsSubsystem::SetLanguage(const FString& Language)
{
	if (UTDGameUserSettings* Settings = UTDGameUserSettings::Get())
	{
		Settings->SetLanguage(Language);
		ApplyLanguage();
		OnSettingsChanged.Broadcast();
	}
}

float UTDSettingsSubsystem::GetMusicVolume() const
{
	const UTDGameUserSettings* Settings = UTDGameUserSettings::Get();
	return Settings ? Settings->GetMusicVolume() : 1.0f;
}

void UTDSettingsSubsystem::SetMusicVolume(float Volume)
{
	if (UTDGameUserSettings* Settings = UTDGameUserSettings::Get())
	{
		Settings->SetMusicVolume(Volume);
		ApplyVolumes();
		OnSettingsChanged.Broadcast();
	}
}

float UTDSettingsSubsystem::GetEffectsVolume() const
{
	const UTDGameUserSettings* Settings = UTDGameUserSettings::Get();
	return Settings ? Settings->GetEffectsVolume() : 1.0f;
}

void UTDSettingsSubsystem::SetEffectsVolume(float Volume)
{
	if (UTDGameUserSettings* Settings = UTDGameUserSettings::Get())
	{
		Settings->SetEffectsVolume(Volume);
		ApplyVolumes();
		OnSettingsChanged.Broadcast();
	}
}

ETDGraphicsQuality UTDSettingsSubsystem::GetGraphicsQuality() const
{
	const UTDGameUserSettings* Settings = UTDGameUserSettings::Get();
	// -1 means the device profile set mixed levels; levels above High (Epic) show as High.
	const int32 Level = Settings ? Settings->GetOverallScalabilityLevel() : -1;
	return Level < 0 ? ETDGraphicsQuality::High
					 : static_cast<ETDGraphicsQuality>(FMath::Min(Level, static_cast<int32>(ETDGraphicsQuality::High)));
}

void UTDSettingsSubsystem::SetGraphicsQuality(ETDGraphicsQuality Quality)
{
	if (UTDGameUserSettings* Settings = UTDGameUserSettings::Get())
	{
		Settings->SetOverallScalabilityLevel(static_cast<int32>(Quality));
		Settings->ApplyNonResolutionSettings();
		OnSettingsChanged.Broadcast();
	}
}

void UTDSettingsSubsystem::ApplyFrameRateLimit(bool bInMenu) const
{
	const UTDProjectSettings* ProjectSettings = GetDefault<UTDProjectSettings>();
	const float MaxFPS = bInMenu ? ProjectSettings->MenuMaxFPS : ProjectSettings->GameplayMaxFPS;
	if (GIsEditor)
	{
		// t.MaxFPS is global: in the editor it would also slow down the editor itself.
		UE_LOG(LogTD, Log, TEXT("Frame rate limit %.0f (not applied in the editor)"), MaxFPS);
		return;
	}

	if (GEngine)
	{
		GEngine->SetMaxFPS(MaxFPS);
	}
}

void UTDSettingsSubsystem::SaveSettings()
{
	if (UTDGameUserSettings* Settings = UTDGameUserSettings::Get())
	{
		Settings->SaveSettings();
	}
}

void UTDSettingsSubsystem::ApplyLanguage() const
{
	FString Culture = GetLanguage();
	const TArray<FString> Available = GetAvailableLanguages();
	if (Culture.IsEmpty())
	{
		// Device language, if the game is translated to it (ru-RU -> ru).
		const FString DeviceLanguage = FInternationalization::Get().GetDefaultLanguage()->GetTwoLetterISOLanguageName();
		Culture = Available.Contains(DeviceLanguage) ? DeviceLanguage : FString(TDSettings::FallbackLanguage);
	}

#if WITH_EDITOR
	if (GIsEditor)
	{
		// In the editor only the game texts switch; the editor keeps its own language.
		FTextLocalizationManager::Get().EnableGameLocalizationPreview(Culture);
		return;
	}
#endif
	FInternationalization::Get().SetCurrentCulture(Culture);
}

void UTDSettingsSubsystem::ApplyVolumes() const
{
	const UTDProjectSettings* ProjectSettings = GetDefault<UTDProjectSettings>();
	USoundMix* SoundMix = ProjectSettings->SettingsSoundMix.LoadSynchronous();
	const UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (!SoundMix || !World)
	{
		return;
	}

	const auto SetClassVolume = [World, SoundMix](const TSoftObjectPtr<USoundClass>& SoundClass, float Volume)
	{
		if (USoundClass* LoadedClass = SoundClass.LoadSynchronous())
		{
			UGameplayStatics::SetSoundMixClassOverride(World, SoundMix, LoadedClass, Volume, 1.0f, 0.0f, true);
		}
	};
	SetClassVolume(ProjectSettings->MusicSoundClass, GetMusicVolume());
	SetClassVolume(ProjectSettings->EffectsSoundClass, GetEffectsVolume());
	UGameplayStatics::PushSoundMixModifier(World, SoundMix);
}

void UTDSettingsSubsystem::HandlePostLoadMap(UWorld* LoadedWorld)
{
	ApplyVolumes();
}

void UTDSettingsSubsystem::HandleApplicationWillDeactivate()
{
	SaveSettings();
}
