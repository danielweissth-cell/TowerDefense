#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDCastle.generated.h"

class ATDEnemyBase;
class UStaticMeshComponent;

/**
 * The player's castle at the end of the road. Place it where the paths end.
 * Lives are handled by ATDGameMode; the castle only reacts visually.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDCastle : public AActor
{
	GENERATED_BODY()

public:
	ATDCastle();

protected:
	virtual void BeginPlay() override;

	/** Visual and sound reaction to an enemy breaking in. Called before the enemy is removed. */
	UFUNCTION(BlueprintImplementableEvent, Category = "TD|Castle")
	void OnEnemyReachedCastle(ATDEnemyBase* Enemy);

private:
	void HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Castle")
	TObjectPtr<UStaticMeshComponent> Mesh;
};
