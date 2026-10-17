#include "Level/TDGridOverlay.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/World.h"
#include "Systems/TDBuildGridSubsystem.h"

ATDGridOverlay::ATDGridOverlay()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	FreeCells = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("FreeCells"));
	FreeCells->SetupAttachment(RootComponent);

	BlockedCells = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BlockedCells"));
	BlockedCells->SetupAttachment(RootComponent);

	for (UInstancedStaticMeshComponent* Cells : {FreeCells.Get(), BlockedCells.Get()})
	{
		Cells->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Cells->SetCastShadow(false);
	}
}

void ATDGridOverlay::BeginPlay()
{
	Super::BeginPlay();

	if (UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>())
	{
		Grid->OnCellChanged.AddUObject(this, &ThisClass::HandleCellChanged);
	}
	Refresh();
}

void ATDGridOverlay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>())
	{
		Grid->OnCellChanged.RemoveAll(this);
	}

	Super::EndPlay(EndPlayReason);
}

void ATDGridOverlay::Refresh()
{
	FreeCells->ClearInstances();
	BlockedCells->ClearInstances();

	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	if (!Grid)
	{
		return;
	}

	const float TileScale = Grid->GetCellSize() * TileFraction / TileMeshSize;
	const FVector Scale(TileScale, TileScale, 1.0f);
	const FVector Lift(0.0f, 0.0f, TileHeight);
	for (int32 Y = 0; Y < Grid->GetGridSize().Y; ++Y)
	{
		for (int32 X = 0; X < Grid->GetGridSize().X; ++X)
		{
			const FIntPoint Cell(X, Y);
			const FTransform TileTransform(FQuat::Identity, Grid->GetCellCenter(Cell) + Lift, Scale);
			UInstancedStaticMeshComponent* Target = Grid->CanBuildAt(Cell) ? FreeCells : BlockedCells;
			Target->AddInstance(TileTransform, true);
		}
	}
}

void ATDGridOverlay::HandleCellChanged(FIntPoint Cell)
{
	Refresh();
}
