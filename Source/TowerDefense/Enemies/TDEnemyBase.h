#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagAssetInterface.h"
#include "Enemies/TDEnemyPart.h"
#include "GameplayTagContainer.h"
#include "TDEnemyBase.generated.h"

class ATDPath;
class ATDEnemyBase;
class UStaticMeshComponent;
class UTDEnemyData;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UNiagaraComponent;
class UNiagaraSystem;
class USoundBase;
class UTDHealthComponent;
class UTDStatusEffectComponent;
struct FTDDamageInfo;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnEnemyReachedPathEnd, ATDEnemyBase* /*Enemy*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(FTDOnEnemyKilled, ATDEnemyBase* /*Enemy*/, const FTDDamageInfo& /*KillingBlow*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnEnemyEvaded, ATDEnemyBase* /*Enemy*/);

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
	/** StartDistance: where on the path it appears, cm; LateralOffset: how far right of the path line it keeps, cm. */
	void Initialize(UTDEnemyData* InEnemyData, ATDPath* InPath, float InStartDistance = 0.0f, float InLateralOffset = 0.0f);

	/** Seconds until this enemy releases its next enemies, or a negative value if it releases none. */
	float GetTimeUntilNextRelease() const;

	/**
	 * Rolls the evasion chance against a direct projectile hit. On a dodge the enemy sidesteps, plays its sound and
	 * broadcasts OnEvaded; the caller then deals no damage.
	 */
	bool TryEvade();

	/** Chance to dodge a direct projectile hit (from the stats row), 0..1. */
	float GetEvasionChance() const { return EvasionChance; }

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

	UNiagaraSystem* GetDeathEffect() const { return DeathEffect; }

	float GetEffectScale() const { return EffectScale; }

	USoundBase* GetDeathSound() const { return DeathSound; }

	/** Broadcast once when the enemy reaches the end of its route. */
	FTDOnEnemyReachedPathEnd OnReachedPathEnd;

	/** Broadcast once when the enemy's health reaches zero. */
	FTDOnEnemyKilled OnKilled;

	/** The enemy dodged a direct projectile hit. */
	FTDOnEnemyEvaded OnEvaded;

protected:
	virtual void BeginPlay() override;

private:
	/** Places the actor on the route at the current distance. */
	void UpdateLocationOnPath();

	/** Releases SpawnedEnemy (enemy data) SpawnCount times on a ring around this enemy, along its route. */
	void ReleaseEnemies();

	UFUNCTION()
	void HandleShieldChanged(UTDHealthComponent* ChangedHealthComponent, float Shield, float MaxShield);

	UFUNCTION()
	void HandleDied(UTDHealthComponent* DeadHealthComponent, const FTDDamageInfo& KillingBlow);

	/** Overlays the models with the color of the first active status that has one in StatusTintColors. */
	UFUNCTION()
	void UpdateStatusTint();

	/** Starts the particle effects of statuses that became active and stops those that ended. */
	UFUNCTION()
	void UpdateStatusParticles();

	/** Creates the components of ExtraParts. */
	void CreateExtraParts();

	/** Moves the models up and down with the distance walked: toy hops (DECISIONS #82). */
	/** Moves the main mesh for the walking hop and the dodge sidestep; the path position does not change. */
	void UpdateMeshOffset(float DeltaSeconds);

	/** Turns the bFaceCamera extra parts toward the player's camera. */
	void UpdateCameraFacingParts();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<USceneComponent> Root;

	/** Visual only. Offset it in the Blueprint so the model stands on the road. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Shown while the enemy has shield points left (DT_EnemyStats MaxShield). Set its model in the Blueprint. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UStaticMeshComponent> ShieldMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UTDHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UTDStatusEffectComponent> StatusEffectComponent;

	/** Status highlight: overlay color per Status.* tag, first active one wins. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (Categories = "Status"))
	TMap<FGameplayTag, FLinearColor> StatusTintColors;

	/** Translucent material drawn over the models while a status is active; needs Color and Opacity parameters. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual")
	TObjectPtr<UMaterialInterface> StatusOverlayMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0", ClampMax = "1"))
	float StatusOverlayOpacity = 0.45f;

	/** Enemies this one releases appear on a ring of this radius around it and keep their place in it, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0"))
	float ReleaseRadius = 150.0f;

	/** Extra models attached to the main mesh (a rider). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual")
	TArray<FTDEnemyPart> ExtraParts;

	/** Height of a hop, cm. 0 = no hopping. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0"))
	float HopHeight = 15.0f;

	/** Route distance covered by one hop, cm. Faster enemies hop more often. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "1"))
	float HopLength = 80.0f;

	/** True: bouncing hops that touch the ground (walkers). False: smooth up-and-down (flyers). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual")
	bool bHopTouchesGround = true;

	/** Played where the enemy dies. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual")
	TObjectPtr<UNiagaraSystem> DeathEffect;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Audio")
	TObjectPtr<USoundBase> DeathSound;

	/** Played when the enemy dodges a projectile. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Audio")
	TObjectPtr<USoundBase> EvadeSound;

	/** How far the model jumps aside when it dodges, cm. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0"))
	float DodgeDistance = 60.0f;

	/** Seconds of the sidestep, out and back. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0.05"))
	float DodgeDuration = 0.3f;

	/** Looping particle effect per Status.* tag (fire while burning), shown while the status is active. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (Categories = "Status"))
	TMap<FGameplayTag, TObjectPtr<UNiagaraSystem>> StatusParticleEffects;

	/** Size of DeathEffect and status effects: bigger enemies get bigger effects. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Enemy|Visual", meta = (ClampMin = "0.1"))
	float EffectScale = 1.0f;

private:
	/** Running effects of StatusParticleEffects by status tag. */
	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<UNiagaraComponent>> ActiveStatusParticles;

	UPROPERTY(Transient)
	TObjectPtr<UTDEnemyData> EnemyData;

	UPROPERTY(Transient)
	TObjectPtr<ATDPath> Path;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> StatusOverlay;

	/** Extra parts that turn toward the camera every frame. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<USceneComponent>> CameraFacingParts;

	/** Main mesh offset set in the Blueprint; hops are added to it. */
	FVector MeshBaseLocation = FVector::ZeroVector;

	/** Cached from the stats row, cm/s. */
	float MoveSpeed = 0.0f;

	/** Cached from the stats row, 0..1. */
	float EvasionChance = 0.0f;

	/** Seconds left of the current sidestep, 0 when not dodging. */
	float DodgeTimeLeft = 0.0f;

	/** 1 to the right, -1 to the left. */
	float DodgeSide = 1.0f;

	float DistanceAlongPath = 0.0f;

	/** Sideways shift from the path line, cm (released drones fly in a ring around their mothership). */
	float LateralOffset = 0.0f;

	FTimerHandle ReleaseTimerHandle;

	bool bHasReachedPathEnd = false;
};
