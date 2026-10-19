#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDAudioSubsystem.generated.h"

class ATDEnemyBase;
class ATDTowerBase;
class UAudioComponent;
class UTDAudioData;
class USoundBase;
enum class ETDMatchResult : uint8;
struct FTDDamageInfo;

/**
 * The only place that plays game sounds and music. Plays the sounds of game events by itself (listening to the game
 * mode, game state and spawns), the sounds towers and projectiles ask for, and the music of the map. Sounds are 2D: a phone screen is too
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

	/** Debug: stops the music or starts it again. */
	void ToggleMusic();

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	/** Starts the music of this map: the era's battle music on a level, the menu music elsewhere. */
	void StartMusic();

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

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> Music;

	/** Lives at the last change: only a loss plays the castle hit (cheats may add lives). */
	int32 LastLives = 0;
};
