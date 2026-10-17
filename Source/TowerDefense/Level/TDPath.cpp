#include "Level/TDPath.h"

#include "Components/SplineComponent.h"

ATDPath::ATDPath()
{
	PrimaryActorTick.bCanEverTick = false;

	Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
	RootComponent = Spline;
}

void ATDPath::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Rebuilds the distance lookup table; it goes stale when points are edited outside the spline editor.
	Spline->UpdateSpline();
}

float ATDPath::GetPathLength() const
{
	return Spline->GetSplineLength();
}

FVector ATDPath::GetLocationAtDistance(float Distance) const
{
	return Spline->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
}

FRotator ATDPath::GetRotationAtDistance(float Distance) const
{
	return Spline->GetRotationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
}
