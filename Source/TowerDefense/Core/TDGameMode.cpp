#include "Core/TDGameMode.h"

#include "Core/TDCameraPawn.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDEnemyData.h"
#include "Data/TDEnemyStatsRow.h"
#include "Data/TDLevelData.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Systems/TDBuildGridSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "Towers/TDTowerBase.h"
#include "TowerDefense.h"

ATDGameMode::ATDGameMode()
{
	PlayerControllerClass = ATDPlayerController::StaticClass();
	GameStateClass = ATDGameState::StaticClass();
	DefaultPawnClass = ATDCameraPawn::StaticClass();
}

void ATDGameMode::InitGameState()
{
	Super::InitGameState();

	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!ensureMsgf(TDGameState, TEXT("GameStateClass must derive from ATDGameState")))
	{
		return;
	}

	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	if (!IsValid(LevelData))
	{
		UE_LOG(LogTD, Error, TEXT("Level Data is not set in World Settings of %s"), *GetWorld()->GetMapName());
		return;
	}

	TDGameState->SetLives(LevelData->StartingLives);
	TDGameState->SetGold(LevelData->StartingGold);
}

int32 ATDGameMode::GetBuildCost(const UTDTowerData* TowerData) const
{
	const FTDTowerStatsRow* Stats = IsValid(TowerData) ? TowerData->FindStats(0) : nullptr;
	return Stats ? Stats->Cost : 0;
}

bool ATDGameMode::CanBuildTower(const UTDTowerData* TowerData, const FIntPoint& Cell) const
{
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	const ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!IsValid(TowerData) || !TowerData->FindStats(0) || !Grid || !TDGameState || !Grid->CanBuildAt(Cell))
	{
		return false;
	}

	return bFreeBuild || TDGameState->GetGold() >= GetBuildCost(TowerData);
}

ATDTowerBase* ATDGameMode::BuildTower(UTDTowerData* TowerData, const FIntPoint& Cell)
{
	if (!CanBuildTower(TowerData, Cell))
	{
		return nullptr;
	}

	UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!SpawnSubsystem)
	{
		return nullptr;
	}

	ATDTowerBase* Tower = SpawnSubsystem->SpawnTower(TowerData, FTransform(Grid->GetCellCenter(Cell)), false);
	if (!IsValid(Tower))
	{
		return nullptr;
	}

	Tower->SetGridCell(Cell);
	Grid->SetOccupant(Cell, Tower);
	if (!bFreeBuild)
	{
		TDGameState->SetGold(TDGameState->GetGold() - GetBuildCost(TowerData));
	}
	return Tower;
}

void ATDGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->OnEnemyReachedPathEnd.AddUObject(this, &ThisClass::HandleEnemyReachedPathEnd);
		SpawnSubsystem->OnEnemyKilled.AddUObject(this, &ThisClass::HandleEnemyKilled);
	}

	if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
	{
		TDGameState->OnLivesChanged.AddDynamic(this, &ThisClass::HandleLivesChanged);
	}
}

void ATDGameMode::HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy)
{
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	const UTDEnemyData* EnemyData = IsValid(Enemy) ? Enemy->GetEnemyData() : nullptr;
	const FTDEnemyStatsRow* Stats = IsValid(EnemyData) ? EnemyData->FindStats() : nullptr;
	if (!TDGameState || !Stats)
	{
		return;
	}

	TDGameState->SetLives(TDGameState->GetLives() - Stats->LivesCost);
}

void ATDGameMode::HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow)
{
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	const UTDEnemyData* EnemyData = IsValid(Enemy) ? Enemy->GetEnemyData() : nullptr;
	const FTDEnemyStatsRow* Stats = IsValid(EnemyData) ? EnemyData->FindStats() : nullptr;
	if (!TDGameState || !Stats)
	{
		return;
	}

	TDGameState->SetGold(TDGameState->GetGold() + Stats->GoldReward);
}

void ATDGameMode::HandleLivesChanged(int32 Lives)
{
	if (Lives > 0)
	{
		// Lives can only come back after defeat through cheats; allow defeat to happen again.
		bIsDefeated = false;
		return;
	}

	if (bIsDefeated)
	{
		return;
	}

	// Full defeat flow (screen, restart) comes with Stage 4.
	bIsDefeated = true;
	UE_LOG(LogTD, Log, TEXT("Defeat: no lives left"));
}
