#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDEnemyBase.generated.h"

class ATDPath;
class ATDEnemyBase;
class UStaticMeshComponent;
class UTDEnemyData;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnEnemyReachedPathEnd, ATDEnemyBase* /*Enemy*/);

/**
 * Enemy that moves along an ATDPath by distance, without CharacterMovement.
 * Created only through UTDSpawnSubsystem, which calls Initialize before BeginPlay.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDEnemyBase : public AActor
{
	GENERATED_BODY()

public:
	ATDEnemyBase();

	/** Sets the enemy type and route. Must be called before BeginPlay. */
	void Initialize(UTDEnemyData* InEnemyData, ATDPath* InPath);

	virtual void Tick(float DeltaSeconds) override;

	UTDEnemyData* GetEnemyData() const { return EnemyData; }

	/** Broadcast once when the enemy reaches the end of its route. */
	FTDOnEnemyReachedPathEnd OnReachedPathEnd;

protected:
	virtual void BeginPlay() override;

private:
	/** Places the actor on the route at the current distance. */
	void UpdateLocationOnPath();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<USceneComponent> Root;

	/** Visual only. Offset it in the Blueprint so the model stands on the road. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UStaticMeshComponent> Mesh;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDEnemyData> EnemyData;

	UPROPERTY(Transient)
	TObjectPtr<ATDPath> Path;

	/** Cached from the stats row, cm/s. */
	float MoveSpeed = 0.0f;

	float DistanceAlongPath = 0.0f;

	bool bHasReachedPathEnd = false;
};
