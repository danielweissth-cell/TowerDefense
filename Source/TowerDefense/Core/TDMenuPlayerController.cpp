#include "Core/TDMenuPlayerController.h"

#include "Core/TDMenuGameMode.h"
#include "Engine/World.h"

ATDMenuPlayerController::ATDMenuPlayerController()
{
	// The cursor is only visible on desktop (editor testing); phones have no cursor.
	bShowMouseCursor = true;
}

void ATDMenuPlayerController::StartGame()
{
	if (ATDMenuGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDMenuGameMode>())
	{
		GameMode->StartGame();
	}
}
