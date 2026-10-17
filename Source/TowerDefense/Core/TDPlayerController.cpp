#include "Core/TDPlayerController.h"

#include "Blueprint/UserWidget.h"
#include "Core/TDCheatManager.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "TowerDefense.h"

ATDPlayerController::ATDPlayerController()
{
	CheatClass = UTDCheatManager::StaticClass();

	// The cursor is only visible on desktop (editor testing); phones have no cursor.
	bShowMouseCursor = true;
}

void ATDPlayerController::BeginPlay()
{
	Super::BeginPlay();

	CreateDebugHUD();

	if (!ensureMsgf(GameplayMappingContext, TEXT("GameplayMappingContext is not set in %s"), *GetClass()->GetName()))
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(InputSubsystem))
	{
		InputSubsystem->AddMappingContext(GameplayMappingContext, 0);
	}
	else
	{
		UE_LOG(LogTD, Error, TEXT("Enhanced Input subsystem not found, gameplay input is disabled"));
	}
}

void ATDPlayerController::CreateDebugHUD()
{
	if (!ensureMsgf(DebugHUDWidgetClass, TEXT("DebugHUDWidgetClass is not set in %s"), *GetClass()->GetName()))
	{
		return;
	}

	DebugHUDWidget = CreateWidget<UUserWidget>(this, DebugHUDWidgetClass);
	if (IsValid(DebugHUDWidget))
	{
		DebugHUDWidget->AddToViewport();
	}
}
