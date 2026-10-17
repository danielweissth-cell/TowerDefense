#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "TDEnemyBase.generated.h"

class ATDPath;
class ATDEnemyBase;
class UStaticMeshComponent;
class UTDEnemyData;
class UMaterialInstanceDynamic;
class UTDHealthComponent;
class UTDStatusEffectComponent;
struct FTDDamageInfo;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnEnemyReachedPathEnd, ATDEnemyBase* /*Enemy*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FTDOnEnemyKilled, ATDEnemyBase* /*Enemy*/, const FTDDamageInfo& /*KillingBlow*/);

/**
 * Enemy that moves along an ATDPath by distance, without CharacterMovement.
 * Created only through UTDSpawnSubsystem, which calls Initialize before BeginPlay.
 * Its gameplay tags (Enemy.Ground, Enemy.Air...) come from UTDEnemyData.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDEnemyBase : public AActor, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:
	ATDEnemyBase();

	/** Sets the enemy type and route. Must be called before BeginPlay. */
	void Initialize(UTDEnemyData* InEnemyData, ATDPath* InPath);

	virtual void Tick(float DeltaSeconds) override;

	virtual void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override;

	UTDEnemyData* GetEnemyData() const { return EnemyData; }

	UTDHealthComponent* GetHealthComponent() const { return HealthComponent; }

	UTDStatusEffectComponent* GetStatusEffectComponent() const { return StatusEffectComponent; }

	/** Point projectiles fly to: the center of the enemy's model. */
	FVector GetAimLocation() const;

	/** Where the enemy will be after Seconds at its current speed (on its route, not past the end). */
	FVector PredictLocation(float Seconds) const;

	/** How far the enemy still has to go to the castle, cm. Towers target the smallest value first. */
	float GetRemainingPathDistance() const;

	/** Broadcast once when the enemy reaches the end of its route. */
	FTDOnEnemyReachedPathEnd OnReachedPathEnd;

	/** Broadcast once when the enemy's health reaches zero. */
	FTDOnEnemyKilled OnKilled;

protected:
	virtual void BeginPlay() override;

private:
	/** Places the actor on the route at the current distance. */
	void UpdateLocationOnPath();

	UFUNCTION()
	void HandleDied(UTDHealthComponent* DeadHealthComponent, const FTDDamageInfo& KillingBlow);

	/** Tints the mesh by the first active status that has a color in StatusTintColors. */
	UFUNCTION()
	void UpdateStatusTint();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<USceneComponent> Root;

	/** Visual only. Offset it in the Blueprint so the model stands on the road. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UTDHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UTDStatusEffectComponent> StatusEffectComponent;

	/** Prototype status highlight: mesh color per Status.* tag, first active one wins. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (Categories = "Status"))
	TMap<FGameplayTag, FLinearColor> StatusTintColors;

	/** Vector parameter of the mesh material that the status tint changes. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual")
	FName TintParameterName = TEXT("Color");

	/** How far the mesh color moves toward the status color, 0..1. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0", ClampMax = "1"))
	float StatusTintStrength = 0.7f;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDEnemyData> EnemyData;

	UPROPERTY(Transient)
	TObjectPtr<ATDPath> Path;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> TintMaterial;

	FLinearColor BaseTintColor = FLinearColor::White;

	/** Cached from the stats row, cm/s. */
	float MoveSpeed = 0.0f;

	float DistanceAlongPath = 0.0f;

	bool bHasReachedPathEnd = false;
};
