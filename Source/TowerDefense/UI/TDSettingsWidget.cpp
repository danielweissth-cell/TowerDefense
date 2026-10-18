#include "UI/TDSettingsWidget.h"

#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Engine/GameInstance.h"
#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"

void UTDSettingsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	LanguageButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleLanguageClicked);
	GraphicsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleGraphicsClicked);
	MusicSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleMusicChanged);
	EffectsSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleEffectsChanged);
	BackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackClicked);
	Refresh();
}

void UTDSettingsWidget::NativeDestruct()
{
	if (UTDSettingsSubsystem* Settings = GetSettings())
	{
		Settings->SaveSettings();
	}
	Super::NativeDestruct();
}

UTDSettingsSubsystem* UTDSettingsWidget::GetSettings() const
{
	const UGameInstance* GameInstance = GetGameInstance();
	return GameInstance ? GameInstance->GetSubsystem<UTDSettingsSubsystem>() : nullptr;
}

void UTDSettingsWidget::Refresh()
{
	const UTDSettingsSubsystem* Settings = GetSettings();
	if (!Settings)
	{
		return;
	}

	// Language names are shown in their own language (English, русский), so they need no translation.
	const FString Language = Settings->GetLanguage();
	const FCulturePtr Culture = Language.IsEmpty() ? nullptr : FInternationalization::Get().GetCulture(Language);
	FFormatNamedArguments LanguageArguments;
	LanguageArguments.Add(TEXT("Language"),
		Culture.IsValid() ? FText::AsCultureInvariant(Culture->GetNativeLanguage()) : DeviceLanguageText);
	LanguageLabel->SetText(FText::Format(LanguageFormat, LanguageArguments));

	FFormatNamedArguments GraphicsArguments;
	GraphicsArguments.Add(TEXT("Quality"), QualityNames.FindRef(Settings->GetGraphicsQuality()));
	GraphicsLabel->SetText(FText::Format(GraphicsFormat, GraphicsArguments));

	MusicSlider->SetValue(Settings->GetMusicVolume());
	EffectsSlider->SetValue(Settings->GetEffectsVolume());
}

void UTDSettingsWidget::HandleLanguageClicked()
{
	UTDSettingsSubsystem* Settings = GetSettings();
	if (!Settings)
	{
		return;
	}

	// Device -> each translated language -> device.
	TArray<FString> Options = Settings->GetAvailableLanguages();
	Options.Insert(FString(), 0);
	const int32 Current = Options.IndexOfByKey(Settings->GetLanguage());
	Settings->SetLanguage(Options[(Current + 1) % Options.Num()]);
	Refresh();
}

void UTDSettingsWidget::HandleGraphicsClicked()
{
	if (UTDSettingsSubsystem* Settings = GetSettings())
	{
		const int32 Count = static_cast<int32>(ETDGraphicsQuality::High) + 1;
		const int32 Next = (static_cast<int32>(Settings->GetGraphicsQuality()) + 1) % Count;
		Settings->SetGraphicsQuality(static_cast<ETDGraphicsQuality>(Next));
		Refresh();
	}
}

void UTDSettingsWidget::HandleMusicChanged(float Value)
{
	if (UTDSettingsSubsystem* Settings = GetSettings())
	{
		Settings->SetMusicVolume(Value);
	}
}

void UTDSettingsWidget::HandleEffectsChanged(float Value)
{
	if (UTDSettingsSubsystem* Settings = GetSettings())
	{
		Settings->SetEffectsVolume(Value);
	}
}

void UTDSettingsWidget::HandleBackClicked()
{
	RemoveFromParent();
}
