#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDAudioSubsystem.generated.h"

class ATDEnemyBase;
class ATDTowerBase;
class UTDAudioData;
class USoundBase;
enum class ETDMatchResult : uint8;
struct FTDDamageInfo;

/**
 * The only place that plays game sounds. Plays the sounds of game events by itself (listening to the game mode,
 * game state and spawns) and the sounds towers and projectiles ask for. Sounds are 2D: a phone screen is too
 * small for positional audio to help.
 */
UCLASS()
class TOWERDEFENSE_API UTDAudioSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	/** Plays a one-shot sound. bVaryPitch: slightly random pitch for sounds that repeat often (shots, hits). */
	void PlaySound(USoundBase* Sound, bool bVaryPitch = true) const;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	void HandleWaveStarted(int32 WaveIndex);

	UFUNCTION()
	void HandleLivesChanged(int32 Lives);

	UFUNCTION()
	void HandleGoldRewarded(int32 Amount, FVector WorldLocation);

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	void HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow);

	void HandleTowerBuilt(ATDTowerBase* Tower);

	void HandleTowerUpgraded(ATDTowerBase* Tower);

	void HandleTowerSold(ATDTowerBase* Tower);

	UPROPERTY(Transient)
	TObjectPtr<UTDAudioData> AudioData;

	/** Lives at the last change: only a loss plays the castle hit (cheats may add lives). */
	int32 LastLives = 0;
};
