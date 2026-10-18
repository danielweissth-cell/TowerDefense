#include "Core/TDMenuGameMode.h"

#include "Core/TDMenuPlayerController.h"
#include "Data/TDLevelData.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/TDProgressSubsystem.h"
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

void ATDMenuGameMode::StartLevel(const UTDLevelData* Level)
{
	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!IsValid(Level) || !Progress || !Progress->IsLevelUnlocked(Level))
	{
		return;
	}
	if (Level->Map.IsNull())
	{
		UE_LOG(LogTD, Error, TEXT("Map is not set in %s"), *Level->GetName());
		return;
	}

	UGameplayStatics::OpenLevelBySoftObjectPtr(this, Level->Map);
}
