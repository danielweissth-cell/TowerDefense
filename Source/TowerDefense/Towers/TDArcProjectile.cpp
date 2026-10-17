#include "Towers/TDArcProjectile.h"

#include "Enemies/TDEnemyBase.h"

namespace TDArcProjectile
{
	/** Each pass refines where the target will be when the projectile lands; two are close enough. */
	constexpr int32 LeadPasses = 2;

	/** Keeps the flight visible even when the target is right under the tower, seconds. */
	constexpr float MinFlightTime = 0.2f;
}

void ATDArcProjectile::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
	const ATDEnemyBase* AimTarget = GetTarget();
	LandingLocation = IsValid(AimTarget) ? AimTarget->GetActorLocation() : StartLocation;

	const float Speed = FMath::Max(GetParams().Speed, UE_KINDA_SMALL_NUMBER);
	for (int32 Pass = 0; Pass < TDArcProjectile::LeadPasses && IsValid(AimTarget); ++Pass)
	{
		LandingLocation = AimTarget->PredictLocation(FVector::Dist2D(StartLocation, LandingLocation) / Speed);
	}
	FlightTime = FMath::Max(FVector::Dist2D(StartLocation, LandingLocation) / Speed, TDArcProjectile::MinFlightTime);
}

void ATDArcProjectile::UpdateFlight(float DeltaSeconds)
{
	ElapsedTime += DeltaSeconds;
	const float Alpha = FMath::Min(ElapsedTime / FlightTime, 1.0f);

	// Parabola through both ends, ArcHeight above the straight line at the middle.
	const float ArcHeight = FVector::Dist2D(StartLocation, LandingLocation) * ArcHeightRatio;
	FVector NewLocation = FMath::Lerp(StartLocation, LandingLocation, Alpha);
	NewLocation.Z += 4.0f * ArcHeight * Alpha * (1.0f - Alpha);

	const FVector Direction = (NewLocation - GetActorLocation()).GetSafeNormal();
	if (!Direction.IsNearlyZero())
	{
		SetActorRotation(Direction.Rotation());
	}
	SetActorLocation(NewLocation);

	if (Alpha >= 1.0f)
	{
		Impact(LandingLocation, nullptr);
	}
}
