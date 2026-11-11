#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TDEraLookSubsystem.generated.h"

class APostProcessVolume;
class UTDEraData;
struct FTDEraLook;

/** Gives a level the mood of its era (UTDEraData::Look) when it starts: sun, sky light, sky, fog, post process. */
UCLASS()
class TOWERDEFENSE_API UTDEraLookSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;

	/** Applies an era's look to this world (also the TDEraLook cheat). Does nothing when the look is off. */
	void ApplyLook(const FTDEraLook& Look);

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

private:
	/** Unbound volume above the map's own, holding the era's post process. */
	UPROPERTY(Transient)
	TObjectPtr<APostProcessVolume> LookVolume;
};
