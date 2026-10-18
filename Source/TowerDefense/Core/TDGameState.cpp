#include "Core/TDGameState.h"

void ATDGameState::SetLives(int32 NewLives)
{
	NewLives = FMath::Max(NewLives, 0);
	if (NewLives == Lives)
	{
		return;
	}

	Lives = NewLives;
	OnLivesChanged.Broadcast(Lives);
}

void ATDGameState::SetGold(int32 NewGold)
{
	NewGold = FMath::Max(NewGold, 0);
	if (NewGold == Gold)
	{
		return;
	}

	Gold = NewGold;
	OnGoldChanged.Broadcast(Gold);
}

void ATDGameState::RewardGold(int32 Amount, const FVector& WorldLocation)
{
	if (Amount <= 0)
	{
		return;
	}

	SetGold(Gold + Amount);
	OnGoldRewarded.Broadcast(Amount, WorldLocation);
}

void ATDGameState::SetWave(int32 NewCurrentWave, int32 NewTotalWaves)
{
	if (NewCurrentWave == CurrentWave && NewTotalWaves == TotalWaves)
	{
		return;
	}

	CurrentWave = NewCurrentWave;
	TotalWaves = NewTotalWaves;
	OnWaveChanged.Broadcast(CurrentWave, TotalWaves);
}

void ATDGameState::SetSecondsUntilNextWave(int32 Seconds)
{
	if (Seconds == SecondsUntilNextWave)
	{
		return;
	}

	SecondsUntilNextWave = Seconds;
	OnWaveCountdownChanged.Broadcast(SecondsUntilNextWave);
}

void ATDGameState::SetMatchResult(ETDMatchResult Result, int32 Stars)
{
	if (IsMatchOver() || Result == ETDMatchResult::None)
	{
		return;
	}

	MatchResult = Result;
	StarsEarned = Stars;
	OnMatchEnded.Broadcast(MatchResult);
}

void ATDGameState::SetGameSpeed(float NewGameSpeed)
{
	if (FMath::IsNearlyEqual(NewGameSpeed, GameSpeed))
	{
		return;
	}

	GameSpeed = NewGameSpeed;
	OnGameSpeedChanged.Broadcast(GameSpeed);
}
