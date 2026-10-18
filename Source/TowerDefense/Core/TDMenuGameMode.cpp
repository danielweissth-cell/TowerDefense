#include "Core/TDMenuGameMode.h"

#include "Core/TDMenuPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "TowerDefense.h"

ATDMenuGameMode::ATDMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = ATDMenuPlayerController::StaticClass();
}

void ATDMenuGameMode::StartGame()
{
	if (PlayLevel.IsNull())
	{
		UE_LOG(LogTD, Error, TEXT("PlayLevel is not set in %s"), *GetClass()->GetName());
		return;
	}

	UGameplayStatics::OpenLevelBySoftObjectPtr(this, PlayLevel);
}
