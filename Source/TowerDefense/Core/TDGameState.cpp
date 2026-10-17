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
