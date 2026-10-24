#include "Level/TDPath.h"

#include "Components/SplineComponent.h"
#include "Core/TDGameplayTags.h"
#include "Engine/World.h"
#include "EngineUtils.h"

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

void ATDPath::InitializeRoute(FName InPathId, float InRoadWidth, const TArray<FVector>& WorldPoints)
{
	PathId = InPathId;
	RoadWidth = InRoadWidth;
	Spline->ClearSplinePoints(false);
	for (const FVector& Point : WorldPoints)
	{
		Spline->AddSplinePoint(Point, ESplineCoordinateSpace::World, false);
	}
	for (int32 Index = 0; Index < WorldPoints.Num(); ++Index)
	{
		Spline->SetSplinePointType(Index, ESplinePointType::Linear, false);
	}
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

FGameplayTag ATDPath::GetTravelTag() const
{
	return TDGameplayTags::Enemy_Ground;
}

ATDPath* ATDPath::FindRouteFor(const UWorld* World, const FGameplayTagContainer& EnemyTags, const FName& PathId)
{
	if (!World)
	{
		return nullptr;
	}

	for (ATDPath* Path : TActorRange<ATDPath>(World))
	{
		if (EnemyTags.HasTag(Path->GetTravelTag()) && (PathId.IsNone() || Path->GetPathId() == PathId))
		{
			return Path;
		}
	}
	return nullptr;
}
