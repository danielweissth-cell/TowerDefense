#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDGameMode.generated.h"

class ATDEnemyBase;
class ATDTowerBase;
class UTDTowerData;
struct FTDDamageInfo;

/** Level rules: start, victory, defeat. Wires up the project's controller, state and camera classes. */
UCLASS()
class TOWERDEFENSE_API ATDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDGameMode();

	virtual void InitGameState() override;

	/** Gold needed to build a tower of this type. */
	int32 GetBuildCost(const UTDTowerData* TowerData) const;

	/** True if the cell is free and the player can pay for the tower. */
	bool CanBuildTower(const UTDTowerData* TowerData, const FIntPoint& Cell) const;

	/** Pays for and places a tower on the cell. Returns nullptr if it cannot be built there. */
	ATDTowerBase* BuildTower(UTDTowerData* TowerData, const FIntPoint& Cell);

	/** Debug: towers cost nothing. */
	void SetFreeBuild(bool bInFreeBuild) { bFreeBuild = bInFreeBuild; }

	bool IsFreeBuild() const { return bFreeBuild; }

protected:
	virtual void BeginPlay() override;

private:
	void HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy);

	void HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow);

	UFUNCTION()
	void HandleLivesChanged(int32 Lives);

	bool bIsDefeated = false;

	bool bFreeBuild = false;
};
