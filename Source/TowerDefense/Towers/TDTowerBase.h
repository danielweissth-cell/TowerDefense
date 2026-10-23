#pragma once

#include "CoreMinimal.h"
#include "Combat/TDDamageInfo.h"
#include "Combat/TDStatusEffectSpec.h"
#include "Towers/TDTargetingMode.h"
#include "Towers/TDTowerLevelLook.h"
#include "GameFramework/Actor.h"
#include "TDTowerBase.generated.h"

class ATDEnemyBase;
class USoundBase;
class UStaticMeshComponent;
class UTDTowerData;

/**
 * Tower that picks a target from the living enemies (DECISIONS #51) and turns its turret to it.
 * Ticks only while it has a target (DECISIONS #53).
 * Created only through UTDSpawnSubsystem, which calls Initialize before BeginPlay.
 * A preview tower (build mode ghost) only shows the model: no targeting, no collision.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDTowerBase : public AActor
{
	GENERATED_BODY()

public:
	ATDTowerBase();

	/** Sets the tower type. Must be called before BeginPlay. */
	void Initialize(UTDTowerData* InTowerData, bool bInIsPreview);

	virtual void Tick(float DeltaSeconds) override;

	UTDTowerData* GetTowerData() const { return TowerData; }

	/** Own radius from the stats row, cm: reach of a support aura. Use GetAttackRange for shooting. */
	float GetRange() const { return Range; }

	/** Attack radius on the ground plane with the range bonus of a support tower nearby, cm. */
	float GetAttackRange() const;

	ATDEnemyBase* GetCurrentTarget() const { return CurrentTarget.Get(); }

	bool IsPreview() const { return bIsPreview; }

	/** Build grid cell the tower stands on. */
	const FIntPoint& GetGridCell() const { return GridCell; }

	void SetGridCell(const FIntPoint& InGridCell) { GridCell = InGridCell; }

	/** Current level, 0 = first. */
	int32 GetLevelIndex() const { return LevelIndex; }

	/** True if the tower data has a level after the current one. */
	bool HasNextLevel() const;

	/** Moves to the next level and applies its stats. Gold is handled by ATDGameMode. */
	void Upgrade();

	/** False for support towers (no targetable enemy tags), which never shoot. */
	bool CanShoot() const;

	/** True if the player can switch the targeting mode (towers that pick one target). */
	virtual bool HasTargetingModes() const { return CanShoot(); }

	/** Damage bonus this tower gives to towers around it (0 = no damage aura). */
	float GetAuraDamageBonus() const { return AuraDamageBonus; }

	/** Range bonus this tower gives to towers around it (0 = no range aura). */
	float GetAuraRangeBonus() const { return AuraRangeBonus; }

	/** True for a tower with any aura. */
	bool IsSupport() const { return AuraDamageBonus > 0.0f || AuraRangeBonus > 0.0f; }

	/** Support tower giving this tower the biggest damage bonus, or nullptr (auras do not stack, DECISIONS #78). */
	const ATDTowerBase* FindDamageAuraSource() const;

	/** Support tower giving this tower the biggest range bonus, or nullptr. */
	const ATDTowerBase* FindRangeAuraSource() const;

	/** Best damage bonus from support towers whose aura reaches this tower. */
	float GetReceivedDamageBonus() const;

	/** Best range bonus from support towers whose aura reaches this tower. */
	float GetReceivedRangeBonus() const;

	UFUNCTION(BlueprintPure, Category = "TD|Tower")
	ETDTargetingMode GetTargetingMode() const { return TargetingMode; }

	/** Switches the targeting mode and picks a new target at once. */
	void SetTargetingMode(ETDTargetingMode NewMode);

	/** Gold spent on this tower (build + upgrades); the sell price is a part of it. */
	int32 GetInvestedGold() const { return InvestedGold; }

	void AddInvestedGold(int32 Gold) { InvestedGold += Gold; }

	/** Shows the level's island under the tower if it stands on a water cell. Call after moving the tower. */
	void UpdateFoundation();

protected:
	virtual void BeginPlay() override;

	/** Attacks the aimed target. The default shoots a projectile; other towers hit directly. */
	virtual void Fire(ATDEnemyBase* Target);

	/** Called when the tower switches to another target or loses it (NewTarget = nullptr). */
	virtual void HandleTargetChanged(ATDEnemyBase* NewTarget) {}

	/** Damage of one hit with the bonus of a support tower nearby. */
	FTDDamageInfo MakeDamageInfo();

	/** Damages an enemy directly (no projectile) and applies the on-hit status effects. */
	void HitEnemy(ATDEnemyBase* Enemy, const FTDDamageInfo& DamageInfo) const;

	/** The next shot waits FireInterval from now. */
	void StartFireCooldown();

	/** Alive and of a kind this tower can hit. */
	bool CanAttack(const ATDEnemyBase* Enemy) const;

	/** Visual reaction to an upgrade (model, effect, sound). LevelIndex 0 = first level. */
	UFUNCTION(BlueprintImplementableEvent, Category = "TD|Tower")
	void OnLevelChanged(int32 NewLevelIndex);

private:
	/** Support tower in reach with the biggest value of Bonus, or nullptr. */
	const ATDTowerBase* FindBestAuraSource(float ATDTowerBase::*Bonus) const;

	/** Rebuilds the body of the current level from LevelLooks and puts the turret on top of it. */
	void ApplyLevelLook();

	/** Caches the stats of the current level. Returns false if the row is missing. */
	bool ApplyLevelStats();

	/** Picks the best enemy in range by the targeting mode. */
	void UpdateTarget();

	ATDEnemyBase* FindBestTarget() const;

	void SetCurrentTarget(ATDEnemyBase* NewTarget);

	/** True when the turret points at the target within FireAngleTolerance. */
	bool IsAimedAt(const ATDEnemyBase* Target) const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	/** Island under a tower on water (UTDLevelData::WaterFoundation); hidden on land. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UStaticMeshComponent> FoundationMesh;

	/** Rotates around Z toward the target. Its X axis is the aiming direction. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<USceneComponent> TurretPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UStaticMeshComponent> TurretMesh;

	/** Projectiles start here. Place it at the end of the turret in the Blueprint. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<USceneComponent> Muzzle;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UTDTowerData> TowerData;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Audio")
	TObjectPtr<USoundBase> FireSound;

	/** Body of each level (index 0 = level 1), stacked from parts. Empty = BaseMesh is used as is. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Visual")
	TArray<FTDTowerLevelLook> LevelLooks;

	/** Scale of the body parts (Kenney parts are 1 m wide, a cell is 2 m). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower|Visual", meta = (ClampMin = "0.1"))
	float BodyScale = 1.6f;

	/** How often the tower looks for a better target, seconds. Not balance: affects only responsiveness and cost. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower", meta = (ClampMin = "0.02"))
	float TargetSearchInterval = 0.2f;

	/** The tower fires only when the turret is turned to the target within this angle, degrees. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Tower", meta = (ClampMin = "0", ClampMax = "180"))
	float FireAngleTolerance = 10.0f;

private:
	/** Components of the current body, rebuilt on upgrade. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> BodyComponents;

	TWeakObjectPtr<ATDEnemyBase> CurrentTarget;

	FIntPoint GridCell = FIntPoint::NoneValue;

	/** Level index into UTDTowerData::Levels. */
	int32 LevelIndex = 0;

	int32 InvestedGold = 0;

	ETDTargetingMode TargetingMode = ETDTargetingMode::First;

	bool bIsPreview = false;

	FTimerHandle TargetSearchTimerHandle;

	/** Cached from the stats row. */
	float Range = 0.0f;
	float TurnSpeed = 0.0f;
	float Damage = 0.0f;
	float FireInterval = 0.0f;
	float ProjectileSpeed = 0.0f;
	float SplashRadius = 0.0f;
	float AuraDamageBonus = 0.0f;
	float AuraRangeBonus = 0.0f;
	TArray<FTDStatusEffectSpec> OnHitEffects;

	/** World time when the tower may fire again. */
	double NextFireTime = 0.0;
};
