#include "Core/TDMenuGameMode.h"

#include "Core/TDMenuPlayerController.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/TDSettingsSubsystem.h"
#include "TowerDefense.h"

ATDMenuGameMode::ATDMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = ATDMenuPlayerController::StaticClass();
}

void ATDMenuGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (const UTDSettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<UTDSettingsSubsystem>())
	{
		Settings->ApplyFrameRateLimit(true);
	}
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
