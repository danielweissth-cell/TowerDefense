#include "Systems/TDBuildGridSubsystem.h"

#include "Core/TDProjectSettings.h"
#include "Core/TDWorldSettings.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Level/TDPath.h"
#include "TowerDefense.h"

namespace TDBuildGrid
{
	/** Obstacle probe starts this high above the ground, so the ground and flat road are not hit. */
	constexpr float ObstacleProbeClearance = 20.0f;
	constexpr float ObstacleProbeHeight = 300.0f;
	/** Probe is slightly smaller than the cell, so touching neighbors do not count. */
	constexpr float ObstacleProbeCellFraction = 0.9f;
	/** A road that only touches a cell edge does not block it. */
	constexpr float RoadEdgeTolerance = 1.0f;
	constexpr float RoadSamplesPerCell = 4.0f;
}

void UTDBuildGridSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(InWorld.GetWorldSettings());
	if (!WorldSettings || !WorldSettings->GetLevelData())
	{
		// Not a gameplay level (main menu): nothing to build on.
		return;
	}
	if (WorldSettings->GetGridSize().X <= 0 || WorldSettings->GetGridSize().Y <= 0)
	{
		UE_LOG(LogTD, Error, TEXT("Build grid is not set in World Settings of %s"), *InWorld.GetMapName());
		return;
	}

	Reinitialize();
}

void UTDBuildGridSubsystem::Reinitialize()
{
	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorld()->GetWorldSettings());
	if (!WorldSettings)
	{
		return;
	}

	GridOrigin = WorldSettings->GetGridOrigin();
	GridSize = WorldSettings->GetGridSize();
	CellSize = GetDefault<UTDProjectSettings>()->GridCellSize;
	Cells.Reset();
	Cells.SetNum(GridSize.X * GridSize.Y);

	BlockRoadCells();
	BlockObstacleCells();
	BlockCells(WorldSettings->GetBlockedCells());
	MarkWaterCells(WorldSettings->GetWaterCells());
	OnCellChanged.Broadcast(FIntPoint::NoneValue);
}

bool UTDBuildGridSubsystem::IsValidCell(const FIntPoint& Cell) const
{
	return Cell.X >= 0 && Cell.Y >= 0 && Cell.X < GridSize.X && Cell.Y < GridSize.Y;
}

bool UTDBuildGridSubsystem::WorldToCell(const FVector& WorldLocation, FIntPoint& OutCell) const
{
	if (CellSize <= 0.0f)
	{
		return false;
	}

	OutCell.X = FMath::FloorToInt32((WorldLocation.X - GridOrigin.X) / CellSize);
	OutCell.Y = FMath::FloorToInt32((WorldLocation.Y - GridOrigin.Y) / CellSize);
	return IsValidCell(OutCell);
}

FVector UTDBuildGridSubsystem::GetCellCenter(const FIntPoint& Cell) const
{
	return GridOrigin + FVector((Cell.X + 0.5f) * CellSize, (Cell.Y + 0.5f) * CellSize, 0.0f);
}

bool UTDBuildGridSubsystem::CanBuildAt(const FIntPoint& Cell) const
{
	return IsValidCell(Cell) && !Cells[ToIndex(Cell)].bIsBlocked && !Cells[ToIndex(Cell)].Occupant.IsValid();
}

bool UTDBuildGridSubsystem::IsBlocked(const FIntPoint& Cell) const
{
	return IsValidCell(Cell) && Cells[ToIndex(Cell)].bIsBlocked;
}

bool UTDBuildGridSubsystem::IsWater(const FIntPoint& Cell) const
{
	return IsValidCell(Cell) && Cells[ToIndex(Cell)].bIsWater;
}

AActor* UTDBuildGridSubsystem::GetOccupant(const FIntPoint& Cell) const
{
	return IsValidCell(Cell) ? Cells[ToIndex(Cell)].Occupant.Get() : nullptr;
}

void UTDBuildGridSubsystem::SetOccupant(const FIntPoint& Cell, AActor* Occupant)
{
	if (!ensureMsgf(IsValidCell(Cell), TEXT("SetOccupant: cell %s is outside the grid"), *Cell.ToString()))
	{
		return;
	}

	FTDGridCell& GridCell = Cells[ToIndex(Cell)];
	ensureMsgf(!Occupant || (!GridCell.bIsBlocked && !GridCell.Occupant.IsValid()),
		TEXT("SetOccupant: cell %s is not free"), *Cell.ToString());

	GridCell.Occupant = Occupant;
	OnCellChanged.Broadcast(Cell);
}

bool UTDBuildGridSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDBuildGridSubsystem::BlockRoadCells()
{
	const float SampleStep = CellSize / TDBuildGrid::RoadSamplesPerCell;

	for (const ATDPath* Path : TActorRange<ATDPath>(GetWorld()))
	{
		if (!Path->BlocksBuildGrid())
		{
			continue;
		}

		const float HalfWidth = Path->GetRoadWidth() * 0.5f;
		if (HalfWidth <= 0.0f)
		{
			UE_LOG(LogTD, Warning, TEXT("%s has zero RoadWidth; its road does not block the build grid"),
				*Path->GetName());
			continue;
		}

		const float PathLength = Path->GetPathLength();
		for (float Distance = 0.0f; Distance < PathLength + SampleStep; Distance += SampleStep)
		{
			const FVector Sample = Path->GetLocationAtDistance(FMath::Min(Distance, PathLength));

			// Only cells within HalfWidth of the sample can touch the road there.
			FIntPoint MinCell;
			FIntPoint MaxCell;
			MinCell.X = FMath::FloorToInt32((Sample.X - HalfWidth - GridOrigin.X) / CellSize);
			MinCell.Y = FMath::FloorToInt32((Sample.Y - HalfWidth - GridOrigin.Y) / CellSize);
			MaxCell.X = FMath::FloorToInt32((Sample.X + HalfWidth - GridOrigin.X) / CellSize);
			MaxCell.Y = FMath::FloorToInt32((Sample.Y + HalfWidth - GridOrigin.Y) / CellSize);

			for (int32 Y = MinCell.Y; Y <= MaxCell.Y; ++Y)
			{
				for (int32 X = MinCell.X; X <= MaxCell.X; ++X)
				{
					const FIntPoint Cell(X, Y);
					if (!IsValidCell(Cell))
					{
						continue;
					}

					const FVector2D CellMin(GridOrigin.X + X * CellSize, GridOrigin.Y + Y * CellSize);
					const FBox2D CellBox(CellMin, CellMin + FVector2D(CellSize, CellSize));
					const float DistanceToCell = FMath::Sqrt(CellBox.ComputeSquaredDistanceToPoint(FVector2D(Sample)));
					if (DistanceToCell < HalfWidth - TDBuildGrid::RoadEdgeTolerance)
					{
						Cells[ToIndex(Cell)].bIsBlocked = true;
					}
				}
			}
		}
	}
}

void UTDBuildGridSubsystem::BlockObstacleCells()
{
	const float HalfProbeSide = CellSize * 0.5f * TDBuildGrid::ObstacleProbeCellFraction;
	const FCollisionShape Probe = FCollisionShape::MakeBox(
		FVector(HalfProbeSide, HalfProbeSide, TDBuildGrid::ObstacleProbeHeight * 0.5f));
	const FVector ProbeOffset(0.0f, 0.0f,
		TDBuildGrid::ObstacleProbeClearance + TDBuildGrid::ObstacleProbeHeight * 0.5f);

	FCollisionObjectQueryParams ObjectTypes;
	ObjectTypes.AddObjectTypesToQuery(ECC_WorldStatic);
	ObjectTypes.AddObjectTypesToQuery(ECC_WorldDynamic);
	const FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(TDBuildGridObstacles), false);

	for (int32 Y = 0; Y < GridSize.Y; ++Y)
	{
		for (int32 X = 0; X < GridSize.X; ++X)
		{
			const FIntPoint Cell(X, Y);
			FTDGridCell& GridCell = Cells[ToIndex(Cell)];
			if (!GridCell.bIsBlocked
				&& GetWorld()->OverlapAnyTestByObjectType(GetCellCenter(Cell) + ProbeOffset, FQuat::Identity,
					ObjectTypes, Probe, QueryParams))
			{
				GridCell.bIsBlocked = true;
			}
		}
	}
}

void UTDBuildGridSubsystem::BlockCells(const TArray<FIntPoint>& BlockedCells)
{
	for (const FIntPoint& Cell : BlockedCells)
	{
		if (ensureMsgf(IsValidCell(Cell), TEXT("Blocked cell %s is outside the grid"), *Cell.ToString()))
		{
			Cells[ToIndex(Cell)].bIsBlocked = true;
		}
	}
}

void UTDBuildGridSubsystem::MarkWaterCells(const TArray<FIntPoint>& WaterCells)
{
	for (const FIntPoint& Cell : WaterCells)
	{
		if (ensureMsgf(IsValidCell(Cell), TEXT("Water cell %s is outside the grid"), *Cell.ToString()))
		{
			Cells[ToIndex(Cell)].bIsWater = true;
		}
	}
}
