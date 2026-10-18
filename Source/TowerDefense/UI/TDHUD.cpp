#include "UI/TDHUD.h"

#include "Core/TDGameState.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "UI/TDMatchResultWidget.h"

namespace TDHUD
{
	/** Viewport layer of the debug menu: above the layout (layer 0). */
	constexpr int32 DebugMenuZOrder = 100;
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
	CreateDebugMenu();

	if (ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>())
	{
		TDGameState->OnMatchEnded.AddDynamic(this, &ThisClass::HandleMatchEnded);
	}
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
