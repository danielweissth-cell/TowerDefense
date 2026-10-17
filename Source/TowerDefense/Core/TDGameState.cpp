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
