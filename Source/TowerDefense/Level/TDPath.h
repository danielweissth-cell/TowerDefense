#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "TDPath.generated.h"

class USplineComponent;

/** Ground road that enemies follow. The route is drawn as a spline directly in the level. Base of ATDAirRoute. */
UCLASS()
class TOWERDEFENSE_API ATDPath : public AActor
{
	GENERATED_BODY()

public:
	ATDPath();

	virtual void OnConstruction(const FTransform& Transform) override;

	/** Total route length in centimeters. */
	UFUNCTION(BlueprintPure, Category = "TD|Path")
	float GetPathLength() const;

	/** World location on the route at the given distance from its start. */
	UFUNCTION(BlueprintPure, Category = "TD|Path")
	FVector GetLocationAtDistance(float Distance) const;

	/** World rotation of the route direction at the given distance from its start. */
	UFUNCTION(BlueprintPure, Category = "TD|Path")
	FRotator GetRotationAtDistance(float Distance) const;

	float GetRoadWidth() const { return RoadWidth; }

	const FName& GetPathId() const { return PathId; }

	/** Enemy.* tag of the enemies that travel this route: Enemy.Ground for roads (DECISIONS #66). */
	virtual FGameplayTag GetTravelTag() const;

	/** Sets the route of a level built at run time (custom levels): straight segments through the points. */
	void InitializeRoute(FName InPathId, float InRoadWidth, const TArray<FVector>& WorldPoints);

	/** True if the route blocks build grid cells under it (roads do, air routes do not). */
	virtual bool BlocksBuildGrid() const { return true; }

	/**
	 * Finds the route for an enemy: one whose travel tag the enemy has and, if PathId is set, with that PathId.
	 * Returns nullptr if the level has none.
	 */
	static ATDPath* FindRouteFor(const UWorld* World, const FGameplayTagContainer& EnemyTags, const FName& PathId);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Path")
	TObjectPtr<USplineComponent> Spline;

	/** Name wave groups use to pick this path. May stay empty on a level with one path. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "TD|Path")
	FName PathId;

	/** Width of the road around the spline, cm. Build grid cells under it are blocked (DECISIONS #55). Ignored on air routes. */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "TD|Path", meta = (ClampMin = "0"))
	float RoadWidth = 0.0f;
};
