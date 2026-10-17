#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDPath.generated.h"

class USplineComponent;

/** Ground road that enemies follow. The route is drawn as a spline directly in the level. */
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

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Path")
	TObjectPtr<USplineComponent> Spline;
};
