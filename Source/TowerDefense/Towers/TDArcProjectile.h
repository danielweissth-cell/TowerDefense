#pragma once

#include "CoreMinimal.h"
#include "Towers/TDProjectile.h"
#include "TDArcProjectile.generated.h"

/**
 * Lobbed projectile (catapult stone): flies by an arc to where its target will be at landing time
 * and hits the ground there. Deals area damage, so the tower needs a SplashRadius.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API ATDArcProjectile : public ATDProjectile
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	virtual void UpdateFlight(float DeltaSeconds) override;

protected:
	/** Height of the arc top as a fraction of the flight distance. Visual only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Projectile", meta = (ClampMin = "0"))
	float ArcHeightRatio = 0.35f;

private:
	FVector StartLocation = FVector::ZeroVector;

	FVector LandingLocation = FVector::ZeroVector;

	float FlightTime = 0.0f;

	float ElapsedTime = 0.0f;
};
