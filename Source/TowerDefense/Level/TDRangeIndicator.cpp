#include "Level/TDRangeIndicator.h"

#include "Components/StaticMeshComponent.h"

ATDRangeIndicator::ATDRangeIndicator()
{
	PrimaryActorTick.bCanEverTick = false;

	Disc = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Disc"));
	RootComponent = Disc;
	Disc->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Disc->SetCastShadow(false);
}

void ATDRangeIndicator::ShowAt(const FVector& GroundLocation, float Radius)
{
	const float Scale = Radius / MeshRadius;
	SetActorLocation(GroundLocation + FVector(0.0f, 0.0f, DiscHeight));
	SetActorScale3D(FVector(Scale, Scale, DiscThicknessScale));
	SetActorHiddenInGame(false);
}

void ATDRangeIndicator::Hide()
{
	SetActorHiddenInGame(true);
}
