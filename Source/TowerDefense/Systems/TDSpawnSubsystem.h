#pragma once

#include "CoreMinimal.h"
#include "Core/TDChanceOverride.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDSpawnSubsystem.generated.h"

class ATDEnemyBase;
class ATDPath;
class ATDProjectile;
class ATDTowerBase;
class UTDTowerData;
class UTDEnemyData;
class UNiagaraComponent;
class UNiagaraSystem;
struct FTDDamageInfo;
struct FTDProjectileParams;

DECLARE_MULTICAST_DELEGATE_OneParam(FTDOnEnemyEvent, ATDEnemyBase* /*Enemy*/);

DECLARE_MULTICAST_DELEGATE_TwoParams(FTDOnEnemyReleasedEvent, ATDEnemyBase* /*Enemy*/, ATDEnemyBase* /*Spawner*/);
DECLARE_MULTICAST_DELEGATE_TwoParams(
	FTDOnEnemyKilledEvent, ATDEnemyBase* /*Enemy*/, const FTDDamageInfo& /*KillingBlow*/);

/**
 * The only place where enemies, towers, projectiles and effects are created and removed.
 * Object pooling can be added here without changing callers (DECISIONS #20).
 */
UCLASS()
class TOWERDEFENSE_API UTDSpawnSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/**
	 * Spawns an enemy on the path StartDistance cm from its start, LateralOffset cm right of the path line. Spawner
	 * is the enemy that released it (the mothership), nullptr for wave enemies. Returns nullptr on invalid data.
	 */
	ATDEnemyBase* SpawnEnemy(UTDEnemyData* EnemyData, ATDPath* Path, float StartDistance = 0.0f,
		ATDEnemyBase* Spawner = nullptr, float LateralOffset = 0.0f);

	/** Removes an enemy from the world. */
	void DespawnEnemy(ATDEnemyBase* Enemy);

	void DespawnAllEnemies();

	const TArray<TObjectPtr<ATDEnemyBase>>& GetActiveEnemies() const { return ActiveEnemies; }

	/** Built towers (previews excluded). */
	const TArray<TObjectPtr<ATDTowerBase>>& GetActiveTowers() const { return ActiveTowers; }

	/** Spawns a projectile flying to the target. Removed automatically when it finishes. */
	ATDProjectile* SpawnProjectile(TSubclassOf<ATDProjectile> ProjectileClass, const FTransform& SpawnTransform,
		ATDEnemyBase* Target, const FTDDamageInfo& DamageInfo, const FTDProjectileParams& Params);

	void DespawnProjectile(ATDProjectile* Projectile);

	/** Spawns a tower of the given type. A preview tower only shows the model (build mode ghost). */
	ATDTowerBase* SpawnTower(UTDTowerData* TowerData, const FTransform& SpawnTransform, bool bAsPreview);

	void DespawnTower(ATDTowerBase* Tower);

	/** Spawns a purely visual actor (grid overlay, range indicator). */
	AActor* SpawnEffect(TSubclassOf<AActor> EffectClass, const FTransform& SpawnTransform);

	void DespawnEffect(AActor* Effect);

	/** Plays a one-shot particle effect. Niagara pools the components, so frequent hits stay cheap (DECISIONS #6). */
	void SpawnParticleEffect(UNiagaraSystem* System, const FVector& Location, float Scale = 1.0f);

	/** Plays a looping particle effect attached to a component until StopParticleEffect is called. */
	UNiagaraComponent* SpawnAttachedParticleEffect(UNiagaraSystem* System, USceneComponent* AttachTo,
		const FVector& RelativeLocation, float Scale = 1.0f);

	/** Stops spawning new particles; the effect removes itself when the last ones fade. */
	void StopParticleEffect(UNiagaraComponent* Effect);

	/** Broadcast when an enemy reaches the end of its path, before it is removed. */
	FTDOnEnemyEvent OnEnemyReachedPathEnd;

	/** Broadcast when an enemy dies, before it is removed. */
	FTDOnEnemyKilledEvent OnEnemyKilled;

	/** Broadcast whenever an enemy leaves the level for any reason (killed, reached the castle, cheats). */
	FTDOnEnemyEvent OnEnemyRemoved;

	/** An enemy released another one (the mothership a drone): the new enemy belongs to the spawner's wave. */
	FTDOnEnemyReleasedEvent OnEnemyReleased;

	/** An enemy dodged a direct projectile hit (the HUD shows "Miss!"). */
	FTDOnEnemyEvent OnEnemyEvaded;

	/** Debug override of the enemies' evasion chance (TDEvasion cheat). */
	ETDChanceOverride GetEvasionOverride() const { return EvasionOverride; }

	void SetEvasionOverride(ETDChanceOverride InEvasionOverride) { EvasionOverride = InEvasionOverride; }

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	void HandleEnemyReachedPathEnd(ATDEnemyBase* Enemy);

	void HandleEnemyEvaded(ATDEnemyBase* Enemy);

	void HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow);

	void HandleProjectileFinished(ATDProjectile* Projectile);

	UPROPERTY(Transient)
	TArray<TObjectPtr<ATDEnemyBase>> ActiveEnemies;

	UPROPERTY(Transient)
	TArray<TObjectPtr<ATDTowerBase>> ActiveTowers;

	ETDChanceOverride EvasionOverride = ETDChanceOverride::Normal;
};
