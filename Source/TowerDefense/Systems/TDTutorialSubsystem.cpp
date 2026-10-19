#include "Systems/TDTutorialSubsystem.h"

#include "Core/TDGameMode.h"
#include "Core/TDGameplayTags.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDLevelData.h"
#include "Data/TDTutorialData.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Systems/TDProgressSubsystem.h"
#include "Systems/TDWaveSubsystem.h"

void UTDTutorialSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(InWorld.GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	Tutorial = LevelData ? LevelData->Tutorial : nullptr;
	if (!Tutorial)
	{
		return;
	}

	if (ATDPlayerController* PlayerController = Cast<ATDPlayerController>(InWorld.GetFirstPlayerController()))
	{
		PlayerController->OnBuildStateChanged.AddDynamic(this, &ThisClass::HandleBuildStateChanged);
		PlayerController->OnTowerSelectionChanged.AddDynamic(this, &ThisClass::HandleTowerSelectionChanged);
	}
	if (ATDGameMode* GameMode = InWorld.GetAuthGameMode<ATDGameMode>())
	{
		GameMode->OnTowerBuilt.AddUObject(this, &ThisClass::HandleTowerBuilt);
		GameMode->OnTowerUpgraded.AddUObject(this, &ThisClass::HandleTowerUpgraded);
	}
	if (UTDWaveSubsystem* WaveSubsystem = InWorld.GetSubsystem<UTDWaveSubsystem>())
	{
		WaveSubsystem->OnWaveStarted.AddUObject(this, &ThisClass::HandleWaveStarted);
	}

	const UTDProgressSubsystem* Progress = InWorld.GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!Progress || !Progress->IsTutorialCompleted(Tutorial))
	{
		ShowStep(0);
	}
}

const FTDTutorialStep* UTDTutorialSubsystem::GetCurrentStep() const
{
	return Tutorial && Tutorial->Steps.IsValidIndex(CurrentStepIndex) ? &Tutorial->Steps[CurrentStepIndex] : nullptr;
}

bool UTDTutorialSubsystem::IsLastStep() const
{
	return Tutorial && CurrentStepIndex == Tutorial->Steps.Num() - 1;
}

void UTDTutorialSubsystem::ContinueStep()
{
	const FTDTutorialStep* Step = GetCurrentStep();
	if (Step && !Step->CompleteOn.IsValid())
	{
		ShowStep(CurrentStepIndex + 1);
	}
}

void UTDTutorialSubsystem::Skip()
{
	if (GetCurrentStep())
	{
		Finish();
	}
}

void UTDTutorialSubsystem::Restart()
{
	if (!Tutorial)
	{
		return;
	}

	if (UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>())
	{
		Progress->ForgetTutorial(Tutorial);
	}
	OccurredEvents.Reset();
	ShowStep(0);
}

void UTDTutorialSubsystem::JumpToStep(int32 StepIndex)
{
	if (Tutorial && Tutorial->Steps.IsValidIndex(StepIndex))
	{
		CurrentStepIndex = StepIndex;
		OnTutorialChanged.Broadcast();
	}
}

void UTDTutorialSubsystem::NotifyEvent(FGameplayTag Event)
{
	OccurredEvents.AddTag(Event);
	const FTDTutorialStep* Step = GetCurrentStep();
	if (Step && Step->CompleteOn == Event)
	{
		ShowStep(CurrentStepIndex + 1);
	}
}

bool UTDTutorialSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDTutorialSubsystem::ShowStep(int32 StepIndex)
{
	while (Tutorial->Steps.IsValidIndex(StepIndex) && Tutorial->Steps[StepIndex].CompleteOn.IsValid()
		&& OccurredEvents.HasTagExact(Tutorial->Steps[StepIndex].CompleteOn))
	{
		++StepIndex;
	}

	if (!Tutorial->Steps.IsValidIndex(StepIndex))
	{
		Finish();
		return;
	}

	CurrentStepIndex = StepIndex;
	OnTutorialChanged.Broadcast();
}

void UTDTutorialSubsystem::Finish()
{
	CurrentStepIndex = INDEX_NONE;
	if (UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>())
	{
		Progress->MarkTutorialCompleted(Tutorial);
	}
	OnTutorialChanged.Broadcast();
}

void UTDTutorialSubsystem::HandleBuildStateChanged()
{
	const ATDPlayerController* PlayerController = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController());
	if (PlayerController && PlayerController->IsInBuildMode())
	{
		NotifyEvent(TDGameplayTags::Tutorial_Event_TowerChosen);
	}
}

void UTDTutorialSubsystem::HandleTowerSelectionChanged()
{
	const ATDPlayerController* PlayerController = Cast<ATDPlayerController>(GetWorld()->GetFirstPlayerController());
	if (PlayerController && PlayerController->GetSelectedTower())
	{
		NotifyEvent(TDGameplayTags::Tutorial_Event_TowerSelected);
	}
}

void UTDTutorialSubsystem::HandleTowerBuilt(ATDTowerBase* Tower)
{
	NotifyEvent(TDGameplayTags::Tutorial_Event_TowerBuilt);
}

void UTDTutorialSubsystem::HandleTowerUpgraded(ATDTowerBase* Tower)
{
	NotifyEvent(TDGameplayTags::Tutorial_Event_TowerUpgraded);
}

void UTDTutorialSubsystem::HandleWaveStarted(int32 WaveIndex)
{
	NotifyEvent(TDGameplayTags::Tutorial_Event_WaveStarted);
}
