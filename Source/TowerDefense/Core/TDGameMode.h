#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDGameMode.generated.h"

class ATDEnemyBase;

/** Level rules: start, victory, defeat. Wires up the project's controller, state and camera classes. */
UCLASS()
class TOWERDEFENSE_API ATDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDGameMode();

	virtual void InitGameState() override;

protected:
	virtual void BeginPlay() override;

private:
	void HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy);

	UFUNCTION()
	void HandleLivesChanged(int32 Lives);

	bool bIsDefeated = false;
};
