#include "Core/TDGameMode.h"

#include "Core/TDCameraPawn.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDEnemyData.h"
#include "Data/TDEnemyStatsRow.h"
#include "Data/TDGameRulesData.h"
#include "Data/TDLevelData.h"
#include "Data/TDTowerData.h"
#include "Data/TDTowerStatsRow.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/GameInstance.h"
#include "Systems/TDBuildGridSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "Systems/TDProgressSubsystem.h"
#include "Systems/TDWaveSubsystem.h"
#include "Kismet/GameplayStatics.h"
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
	if (!SpawnSubsystem)
	{
		return nullptr;
	}

	ATDTowerBase* Tower = SpawnSubsystem->SpawnTower(TowerData, FTransform(Grid->GetCellCenter(Cell)), false);
	if (!IsValid(Tower))
	{
		return nullptr;
	}

	const int32 Cost = bFreeBuild ? 0 : GetBuildCost(TowerData);
	TrySpendGold(Cost);
	Tower->AddInvestedGold(Cost);
	Tower->SetGridCell(Cell);
	Grid->SetOccupant(Cell, Tower);
	OnTowerBuilt.Broadcast(Tower);
	return Tower;
}

int32 ATDGameMode::GetUpgradeCost(const ATDTowerBase* Tower) const
{
	if (!IsValid(Tower) || !Tower->HasNextLevel())
	{
		return 0;
	}

	const FTDTowerStatsRow* NextStats = Tower->GetTowerData()->FindStats(Tower->GetLevelIndex() + 1);
	return NextStats ? NextStats->Cost : 0;
}

bool ATDGameMode::CanUpgradeTower(const ATDTowerBase* Tower) const
{
	const ATDGameState* TDGameState = GetGameState<ATDGameState>();
	return IsValid(Tower) && !Tower->IsPreview() && Tower->HasNextLevel() && TDGameState
		&& (bFreeBuild || TDGameState->GetGold() >= GetUpgradeCost(Tower));
}

bool ATDGameMode::UpgradeTower(ATDTowerBase* Tower)
{
	if (!CanUpgradeTower(Tower))
	{
		return false;
	}

	const int32 Cost = bFreeBuild ? 0 : GetUpgradeCost(Tower);
	TrySpendGold(Cost);
	Tower->AddInvestedGold(Cost);
	Tower->Upgrade();
	OnTowerUpgraded.Broadcast(Tower);
	return true;
}

int32 ATDGameMode::GetSellValue(const ATDTowerBase* Tower) const
{
	if (!IsValid(Tower) || !ensureMsgf(GameRules, TEXT("GameRules is not set in %s"), *GetClass()->GetName()))
	{
		return 0;
	}

	return FMath::FloorToInt32(Tower->GetInvestedGold() * GameRules->SellRefundRatio);
}

void ATDGameMode::SellTower(ATDTowerBase* Tower)
{
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!IsValid(Tower) || Tower->IsPreview() || !TDGameState || !Grid || !SpawnSubsystem)
	{
		return;
	}

	TDGameState->SetGold(TDGameState->GetGold() + GetSellValue(Tower));
	if (Grid->GetOccupant(Tower->GetGridCell()) == Tower)
	{
		Grid->SetOccupant(Tower->GetGridCell(), nullptr);
	}
	OnTowerSold.Broadcast(Tower);
	SpawnSubsystem->DespawnTower(Tower);
}

bool ATDGameMode::TrySpendGold(int32 Amount)
{
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!TDGameState || TDGameState->GetGold() < Amount)
	{
		return false;
	}

	TDGameState->SetGold(TDGameState->GetGold() - Amount);
	return true;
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

	if (UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>())
	{
		WaveSubsystem->OnWaveStarted.AddUObject(this, &ThisClass::HandleWaveStarted);
		WaveSubsystem->OnCountdownChanged.AddUObject(this, &ThisClass::HandleWaveCountdownChanged);
		WaveSubsystem->OnAllWavesCompleted.AddUObject(this, &ThisClass::HandleAllWavesCompleted);
		if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
		{
			TDGameState->SetWave(0, WaveSubsystem->GetWaveCount());
		}
	}

	if (GameRules && !GameRules->GameSpeeds.IsEmpty())
	{
		SetGameSpeed(GameRules->GameSpeeds[0]);
	}
}

void ATDGameMode::CycleGameSpeed()
{
	if (!ensureMsgf(GameRules && !GameRules->GameSpeeds.IsEmpty(), TEXT("GameSpeeds are not set in GameRules")))
	{
		return;
	}

	GameSpeedIndex = (GameSpeedIndex + 1) % GameRules->GameSpeeds.Num();
	SetGameSpeed(GameRules->GameSpeeds[GameSpeedIndex]);
}

void ATDGameMode::SetGameSpeed(float GameSpeed)
{
	UGameplayStatics::SetGlobalTimeDilation(this, GameSpeed);
	if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
	{
		TDGameState->SetGameSpeed(GameSpeed);
	}
}

bool ATDGameMode::CanCallNextWave() const
{
	const UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>();
	return WaveSubsystem && WaveSubsystem->CanStartNextWave();
}

int32 ATDGameMode::GetEarlyWaveBonus() const
{
	const UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>();
	if (!WaveSubsystem || !GameRules || WaveSubsystem->GetSecondsUntilNextWave() <= 0)
	{
		return 0;
	}

	return WaveSubsystem->GetSecondsUntilNextWave() * GameRules->EarlyWaveGoldPerSecond;
}

void ATDGameMode::CallNextWave()
{
	UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>();
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!WaveSubsystem || !TDGameState || !WaveSubsystem->CanStartNextWave())
	{
		return;
	}

	// The bonus depends on the countdown, which StartNextWave stops.
	const int32 Bonus = GetEarlyWaveBonus();
	if (WaveSubsystem->StartNextWave() && Bonus > 0)
	{
		TDGameState->SetGold(TDGameState->GetGold() + Bonus);
	}
}

void ATDGameMode::HandleWaveStarted(int32 WaveIndex)
{
	const UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>();
	if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
	{
		TDGameState->SetWave(WaveIndex + 1, WaveSubsystem ? WaveSubsystem->GetWaveCount() : 0);
	}
}

void ATDGameMode::HandleWaveCountdownChanged(int32 SecondsLeft)
{
	if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
	{
		TDGameState->SetSecondsUntilNextWave(SecondsLeft);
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

	TDGameState->RewardGold(Stats->GoldReward, Enemy->GetAimLocation());
	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->SpawnParticleEffect(GoldRewardEffect, Enemy->GetAimLocation());
	}
}

void ATDGameMode::HandleAllWavesCompleted()
{
	EndMatch(ETDMatchResult::Victory);
}

void ATDGameMode::HandleLivesChanged(int32 Lives)
{
	if (Lives <= 0)
	{
		EndMatch(ETDMatchResult::Defeat);
	}
}

void ATDGameMode::EndMatch(ETDMatchResult Result)
{
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!TDGameState || TDGameState->IsMatchOver() || Result == ETDMatchResult::None)
	{
		return;
	}

	if (UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>())
	{
		WaveSubsystem->StopWaves();
	}

	int32 Stars = 0;
	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	if (Result == ETDMatchResult::Victory && IsValid(LevelData))
	{
		Stars = LevelData->GetStarsForLives(TDGameState->GetLives());
		if (UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>())
		{
			Progress->RecordVictory(LevelData, Stars);
		}
	}

	// Pausing freezes enemies, towers and timers; the UI keeps working.
	UGameplayStatics::SetGamePaused(this, true);
	UE_LOG(LogTD, Log, TEXT("Match ended: %s, %d stars"), *UEnum::GetValueAsString(Result), Stars);
	TDGameState->SetMatchResult(Result, Stars);
}

void ATDGameMode::RestartMatch()
{
	UGameplayStatics::OpenLevel(this, FName(UGameplayStatics::GetCurrentLevelName(this)));
}

UTDLevelData* ATDGameMode::GetUnlockedNextLevel() const
{
	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorldSettings());
	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	UTDLevelData* NextLevel =
		WorldSettings && Progress ? Progress->GetNextLevel(WorldSettings->GetLevelData()) : nullptr;
	return NextLevel && Progress->IsLevelUnlocked(NextLevel) && !NextLevel->Map.IsNull() ? NextLevel : nullptr;
}

void ATDGameMode::StartNextLevel()
{
	if (const UTDLevelData* NextLevel = GetUnlockedNextLevel())
	{
		UGameplayStatics::OpenLevelBySoftObjectPtr(this, NextLevel->Map);
	}
}

void ATDGameMode::ReturnToMainMenu()
{
	if (MainMenuLevel.IsNull())
	{
		UE_LOG(LogTD, Error, TEXT("MainMenuLevel is not set in %s"), *GetClass()->GetName());
		return;
	}

	UGameplayStatics::OpenLevelBySoftObjectPtr(this, MainMenuLevel);
}
