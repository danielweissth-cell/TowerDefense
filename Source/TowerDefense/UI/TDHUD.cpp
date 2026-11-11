#include "UI/TDHUD.h"

#include "Core/TDGameState.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Systems/TDSpawnSubsystem.h"
#include "Systems/TDWaveSubsystem.h"
#include "UI/TDAnnouncementWidget.h"
#include "UI/TDFloatingTextWidget.h"
#include "UI/TDMatchResultWidget.h"

namespace TDHUD
{
	/** Viewport layer of the debug menu: above the layout (layer 0). */
	constexpr int32 DebugMenuZOrder = 100;
	/** Viewport layer of floating texts: under the layout, as they belong to the world, not the HUD. */
	constexpr int32 FloatingTextZOrder = -1;
}

UUserWidget* ATDHUD::PushWidget(ETDUILayer Layer, TSubclassOf<UUserWidget> WidgetClass)
{
	if (!IsValid(Layout) || !WidgetClass)
	{
		return nullptr;
	}

	UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass);
	Layout->AddToLayer(Layer, Widget);
	return Widget;
}

void ATDHUD::RemoveWidget(UUserWidget* Widget)
{
	if (IsValid(Widget))
	{
		Widget->RemoveFromParent();
	}
}

void ATDHUD::ShowPauseMenu()
{
	if (!IsValid(PauseMenu))
	{
		PauseMenu = PushWidget(ETDUILayer::Menu, PauseMenuClass);
	}
}

void ATDHUD::HidePauseMenu()
{
	RemoveWidget(PauseMenu);
	PauseMenu = nullptr;
}

void ATDHUD::ShowSettings()
{
	PushWidget(ETDUILayer::Menu, SettingsClass);
}

void ATDHUD::ShowLevelSelect()
{
	PushWidget(ETDUILayer::Menu, LevelSelectClass);
}

void ATDHUD::BeginPlay()
{
	Super::BeginPlay();

	if (!ensureMsgf(LayoutClass, TEXT("LayoutClass is not set in %s"), *GetClass()->GetName()))
	{
		return;
	}

	Layout = CreateWidget<UTDUILayoutWidget>(GetOwningPlayerController(), LayoutClass);
	if (!IsValid(Layout))
	{
		return;
	}
	Layout->AddToViewport();
	PushWidget(ETDUILayer::Game, GameHUDClass);
	PushWidget(ETDUILayer::Game, TutorialHintClass);
	CreateDebugMenu();

	if (ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>())
	{
		TDGameState->OnMatchEnded.AddDynamic(this, &ThisClass::HandleMatchEnded);
		TDGameState->OnGoldRewarded.AddDynamic(this, &ThisClass::HandleGoldRewarded);
	}
	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->OnEnemyEvaded.AddUObject(this, &ThisClass::HandleEnemyEvaded);
	}
	if (UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>())
	{
		WaveSubsystem->OnSecretBossSpawned.AddUObject(this, &ThisClass::HandleSecretBossSpawned);
	}
}

void ATDHUD::HandleGoldRewarded(int32 Amount, FVector WorldLocation)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Gold"), FText::AsNumber(Amount));
	ShowFloatingText(FText::Format(GoldRewardFormat, Arguments), WorldLocation);
}

void ATDHUD::HandleEnemyEvaded(ATDEnemyBase* Enemy)
{
	if (IsValid(Enemy))
	{
		ShowFloatingText(EvadedText, Enemy->GetAimLocation());
	}
}

void ATDHUD::HandleSecretBossSpawned(ATDEnemyBase* Boss)
{
	if (UTDAnnouncementWidget* Announcement = Cast<UTDAnnouncementWidget>(PushWidget(ETDUILayer::Game, AnnouncementClass)))
	{
		Announcement->Show(SecretBossText);
	}
}

void ATDHUD::ShowFloatingText(const FText& Text, const FVector& WorldLocation)
{
	if (!FloatingTextClass)
	{
		return;
	}

	TObjectPtr<UTDFloatingTextWidget>* FreeText =
		FloatingTexts.FindByPredicate([](const UTDFloatingTextWidget* Widget) { return !Widget->IsShowing(); });
	UTDFloatingTextWidget* FloatingText = FreeText ? FreeText->Get() : nullptr;
	if (!FloatingText && FloatingTexts.Num() < MaxFloatingTexts)
	{
		FloatingText = CreateWidget<UTDFloatingTextWidget>(GetOwningPlayerController(), FloatingTextClass);
		if (!FloatingText)
		{
			return;
		}
		FloatingText->AddToViewport(TDHUD::FloatingTextZOrder);
		FloatingTexts.Add(FloatingText);
	}
	if (!FloatingText)
	{
		FloatingText = FloatingTexts[NextFloatingTextIndex];
		NextFloatingTextIndex = (NextFloatingTextIndex + 1) % FloatingTexts.Num();
	}

	FloatingText->Show(Text, WorldLocation);
}

void ATDHUD::CreateDebugMenu()
{
#if !UE_BUILD_SHIPPING
	APlayerController* PlayerController = GetOwningPlayerController();
	if (!PlayerController || !DebugMenuClass)
	{
		return;
	}

	// The menu runs cheats; packaged Development builds do not create the cheat manager by themselves.
	if (!PlayerController->CheatManager)
	{
		PlayerController->EnableCheats();
	}

	if (UUserWidget* DebugMenu = CreateWidget<UUserWidget>(PlayerController, DebugMenuClass))
	{
		DebugMenu->AddToViewport(TDHUD::DebugMenuZOrder);
	}
#endif
}

void ATDHUD::HandleMatchEnded(ETDMatchResult Result)
{
	if (UTDMatchResultWidget* ResultWidget = Cast<UTDMatchResultWidget>(PushWidget(ETDUILayer::Menu, MatchResultClass)))
	{
		const ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
		ResultWidget->SetResult(Result, TDGameState ? TDGameState->GetStarsEarned() : 0);
	}
}
