#include "Core/TDMenuPlayerController.h"

#include "Core/TDCheatManager.h"
#include "Core/TDMenuGameMode.h"
#include "Engine/World.h"

ATDMenuPlayerController::ATDMenuPlayerController()
{
	// The cursor is only visible on desktop (editor testing); phones have no cursor.
	bShowMouseCursor = true;

	// Progress cheats work in the menu too.
	CheatClass = UTDCheatManager::StaticClass();
}

void ATDMenuPlayerController::StartLevel(UTDLevelData* Level)
{
	if (ATDMenuGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDMenuGameMode>())
	{
		GameMode->StartLevel(Level);
	}
}
