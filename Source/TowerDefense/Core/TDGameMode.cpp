#include "Core/TDGameMode.h"

#include "Core/TDCameraPawn.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"

ATDGameMode::ATDGameMode()
{
	PlayerControllerClass = ATDPlayerController::StaticClass();
	GameStateClass = ATDGameState::StaticClass();
	DefaultPawnClass = ATDCameraPawn::StaticClass();
}
