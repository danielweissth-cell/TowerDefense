#include "Level/TDCustomLevelBuilder.h"

#include "Components/StaticMeshComponent.h"
#include "Core/TDProjectSettings.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDCustomLevel.h"
#include "Data/TDEraData.h"
#include "Data/TDLevelData.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Level/TDAirRoute.h"
#include "Level/TDCastle.h"
#include "Level/TDPath.h"
#include "Level/TDTileLayer.h"
#include "TowerDefense.h"

namespace TDCustomLevelBuilder
{
	// Board sides as cell steps: +X is toward the headquarters end, +Y to the right.
	const FIntPoint North(1, 0);
	const FIntPoint East(0, 1);
	const FIntPoint South(-1, 0);
	const FIntPoint West(0, -1);

	/** Height of the castle actor; its look comes from the theme pieces, it only takes the enemies. */
	constexpr float CastleHeight = 150.0f;

	FIntPoint Turn(const FIntPoint& Direction, int32 QuarterTurns)
	{
		FIntPoint Result = Direction;
		for (int32 Index = 0; Index < (QuarterTurns % 4 + 4) % 4; ++Index)
		{
			// +90 yaw turns +X toward +Y.
			Result = FIntPoint(-Result.Y, Result.X);
		}
		return Result;
	}

	TSet<FIntPoint> Sides(const FTDRoadTile& Tile)
	{
		TSet<FIntPoint> Result;
		if (Tile.bNorth) { Result.Add(North); }
		if (Tile.bEast) { Result.Add(East); }
		if (Tile.bSouth) { Result.Add(South); }
		if (Tile.bWest) { Result.Add(West); }
		return Result;
	}

	/** Finds the tile and the quarter turns that link exactly these sides. */
	const FTDRoadTile* FindRoadTile(const TArray<FTDRoadTile>& Tiles, const TSet<FIntPoint>& Links, int32& OutTurns)
	{
		for (const FTDRoadTile& Tile : Tiles)
		{
			const TSet<FIntPoint> Base = Sides(Tile);
			for (int32 Turns = 0; Turns < 4; ++Turns)
			{
				TSet<FIntPoint> Turned;
				for (const FIntPoint& Side : Base)
				{
					Turned.Add(Turn(Side, Turns));
				}
				if (Turned.Num() == Links.Num() && Turned.Includes(Links))
				{
					OutTurns = Turns;
					return &Tile;
				}
			}
		}
		return nullptr;
	}

	/** The board side a cell on the edge lies on, ZeroValue for an inner cell. */
	FIntPoint OutwardSide(const FIntPoint& Cell, const FIntPoint& GridSize)
	{
		if (Cell.X == 0) { return South; }
		if (Cell.X == GridSize.X - 1) { return North; }
		if (Cell.Y == 0) { return West; }
		if (Cell.Y == GridSize.Y - 1) { return East; }
		return FIntPoint::ZeroValue;
	}

	/** Places a mesh; with bCenter, by the center of its bounds instead of its pivot. */
	void Place(ATDTileLayer* Layer, UStaticMesh* Mesh, const FVector& Location, float Yaw, const FVector& Scale, bool bCenter)
	{
		if (!IsValid(Mesh))
		{
			return;
		}

		const FRotator Rotation(0.0f, Yaw, 0.0f);
		FVector Position = Location;
		if (bCenter)
		{
			const FVector Center = Mesh->GetBoundingBox().GetCenter() * Scale;
			Position -= Rotation.RotateVector(FVector(Center.X, Center.Y, 0.0f));
		}
		Layer->AddTile(Mesh, FTransform(Rotation, Position, Scale));
	}
}

UTDLevelData* FTDCustomLevelBuilder::CreateLevelData(UObject* Outer, const FTDCustomLevel& Level)
{
	if (!Level.IsUsed() || Level.Era->Levels.IsEmpty() || !IsValid(Level.Era->Levels.Last()))
	{
		return nullptr;
	}

	// The era's last campaign level has all its towers and the usual stars and wave timing.
	UTDLevelData* LevelData = DuplicateObject<UTDLevelData>(Level.Era->Levels.Last(), Outer);
	LevelData->DisplayName = Level.Name;
	LevelData->Map.Reset();
	LevelData->Tutorial = nullptr;
	LevelData->WaterFoundation = FTDTowerPart();
	LevelData->StartingGold = Level.StartingGold;
	LevelData->StartingLives = Level.StartingLives;
	LevelData->Waves = Level.Waves;
	return LevelData;
}

void FTDCustomLevelBuilder::BuildWorld(UWorld* World, const FTDCustomLevel& Level)
{
	using namespace TDCustomLevelBuilder;

	const ATDWorldSettings* WorldSettings = World ? Cast<ATDWorldSettings>(World->GetWorldSettings()) : nullptr;
	if (!WorldSettings || !Level.IsUsed())
	{
		return;
	}

	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	const FTDCustomLevelTheme& Theme = Level.Era->CustomLevelTheme;
	const FIntPoint GridSize = WorldSettings->GetGridSize();
	const FVector Origin = WorldSettings->GetGridOrigin();
	const float CellSize = Settings->GridCellSize;
	const auto CellCenter = [&Origin, CellSize](const FIntPoint& Cell)
	{
		return Origin + FVector((Cell.X + 0.5f) * CellSize, (Cell.Y + 0.5f) * CellSize, 0.0f);
	};

	// Road links of every road cell: to its neighbors on the road, out through the board edge, into the headquarters.
	TMap<FIntPoint, TSet<FIntPoint>> Links;
	TSet<FIntPoint> StartCells;
	for (const FTDCustomRoad& Road : Level.Roads)
	{
		if (Road.Cells.IsEmpty())
		{
			continue;
		}
		for (int32 Index = 0; Index + 1 < Road.Cells.Num(); ++Index)
		{
			const FIntPoint Step = Road.Cells[Index + 1] - Road.Cells[Index];
			Links.FindOrAdd(Road.Cells[Index]).Add(Step);
			Links.FindOrAdd(Road.Cells[Index + 1]).Add(FIntPoint(-Step.X, -Step.Y));
		}
		Links.FindOrAdd(Road.Cells[0]).Add(OutwardSide(Road.Cells[0], GridSize));
		Links.FindOrAdd(Road.Cells.Last()).Add(Level.HeadquartersCell - Road.Cells.Last());
		StartCells.Add(Road.Cells[0]);
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ATDTileLayer* Layer = World->SpawnActor<ATDTileLayer>(ATDTileLayer::StaticClass(), FTransform::Identity, SpawnParameters);
	const FVector TileScale(Theme.TileScale);
	for (int32 Y = 0; Y < GridSize.Y; ++Y)
	{
		for (int32 X = 0; X < GridSize.X; ++X)
		{
			const FIntPoint Cell(X, Y);
			const FVector Center = CellCenter(Cell);
			const TSet<FIntPoint>* CellLinks = Links.Find(Cell);
			if (!CellLinks || Theme.bGroundUnderRoads)
			{
				Place(Layer, Theme.GroundMesh, Center + FVector(0.0f, 0.0f, Theme.GroundHeight), 0.0f, TileScale, Theme.bCenterMeshes);
				Place(Layer, Theme.OverlayMesh, Center + FVector(0.0f, 0.0f, Theme.OverlayHeight), 0.0f, TileScale, Theme.bCenterMeshes);
			}
			if (!CellLinks)
			{
				continue;
			}

			int32 Turns = 0;
			const FTDRoadTile* Tile = FindRoadTile(Theme.RoadTiles, *CellLinks, Turns);
			int32 StartTurns = 0;
			if (StartCells.Contains(Cell) && Theme.RoadStartTile.Mesh
				&& FindRoadTile(TArray<FTDRoadTile>{Theme.RoadStartTile}, *CellLinks, StartTurns))
			{
				Tile = &Theme.RoadStartTile;
				Turns = StartTurns;
			}
			if (!Tile)
			{
				UE_LOG(LogTD, Warning, TEXT("Custom level: no road tile of %s links the sides of cell %s"),
					*Level.Era->GetName(), *Cell.ToString());
				continue;
			}
			Place(Layer, Tile->Mesh, Center + FVector(0.0f, 0.0f, Theme.RoadHeight), 90.0f * Turns, TileScale, Theme.bCenterMeshes);
		}
	}

	// Ground around the board: four wide strips of the outer ground mesh, stretched by its bounds.
	if (IsValid(Theme.OuterGroundMesh))
	{
		const FVector MeshSize = Theme.OuterGroundMesh->GetBoundingBox().GetSize();
		const float Width = Settings->CustomLevelOuterGroundWidth;
		const FVector2D Half(GridSize.X * CellSize * 0.5f, GridSize.Y * CellSize * 0.5f);
		const FVector BoardCenter = Origin + FVector(Half.X, Half.Y, Theme.OuterGroundHeight);
		const TArray<TPair<FVector2D, FVector2D>> Strips = {
			{FVector2D(Half.X + Width * 0.5f, 0.0f), FVector2D(Width, (Half.Y + Width) * 2.0f)},
			{FVector2D(-Half.X - Width * 0.5f, 0.0f), FVector2D(Width, (Half.Y + Width) * 2.0f)},
			{FVector2D(0.0f, Half.Y + Width * 0.5f), FVector2D(Half.X * 2.0f, Width)},
			{FVector2D(0.0f, -Half.Y - Width * 0.5f), FVector2D(Half.X * 2.0f, Width)}};
		for (const TPair<FVector2D, FVector2D>& Strip : Strips)
		{
			const FVector Scale(Strip.Value.X / FMath::Max(MeshSize.X, 1.0f), Strip.Value.Y / FMath::Max(MeshSize.Y, 1.0f),
				Theme.OuterGroundScaleZ);
			Place(Layer, Theme.OuterGroundMesh, BoardCenter + FVector(Strip.Key.X, Strip.Key.Y, 0.0f), 0.0f, Scale,
				Theme.bCenterMeshes);
		}
	}

	// The headquarters: the castle actor takes the enemies, the theme pieces show it.
	const FVector HeadquartersCenter = CellCenter(Level.HeadquartersCell);
	if (UClass* CastleClass = Settings->CustomLevelCastleClass.LoadSynchronous())
	{
		if (ATDCastle* Castle = World->SpawnActor<ATDCastle>(CastleClass,
				FTransform(HeadquartersCenter + FVector(0.0f, 0.0f, CastleHeight)), SpawnParameters))
		{
			if (UStaticMeshComponent* Placeholder = Castle->FindComponentByClass<UStaticMeshComponent>())
			{
				Placeholder->SetVisibility(false);
				Placeholder->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			}
		}
	}
	for (const FTDHeadquartersPiece& Piece : Theme.HeadquartersPieces)
	{
		float Height = Piece.BaseHeight;
		for (UStaticMesh* Mesh : Piece.Stack)
		{
			if (!IsValid(Mesh))
			{
				continue;
			}
			const FVector Location = HeadquartersCenter + FVector(Piece.Offset.X, Piece.Offset.Y, Height);
			Place(Layer, Mesh, Location, Piece.Yaw, FVector(Piece.Scale), Theme.bCenterMeshes);
			Height += Mesh->GetBoundingBox().GetSize().Z * Piece.Scale;
		}
	}

	// Routes: from the board edge through every road cell; flyers take the air above the first road.
	for (int32 RoadIndex = 0; RoadIndex < Level.Roads.Num(); ++RoadIndex)
	{
		const FTDCustomRoad& Road = Level.Roads[RoadIndex];
		if (Road.Cells.IsEmpty())
		{
			continue;
		}

		const FIntPoint Outward = OutwardSide(Road.Cells[0], GridSize);
		TArray<FVector> Points = {CellCenter(Road.Cells[0]) + FVector(Outward.X, Outward.Y, 0.0f) * CellSize * 0.5f};
		for (const FIntPoint& Cell : Road.Cells)
		{
			Points.Add(CellCenter(Cell));
		}

		TArray<FVector> RoadPoints = Points;
		for (FVector& Point : RoadPoints)
		{
			Point.Z += Settings->CustomLevelRoadHeight;
		}
		ATDPath* Path = World->SpawnActor<ATDPath>(ATDPath::StaticClass(), FTransform::Identity, SpawnParameters);
		Path->InitializeRoute(FName(*FString::FromInt(RoadIndex)), CellSize, RoadPoints);

		if (RoadIndex == 0)
		{
			for (FVector& Point : Points)
			{
				Point.Z += Settings->CustomLevelAirHeight;
			}
			ATDAirRoute* AirRoute =
				World->SpawnActor<ATDAirRoute>(ATDAirRoute::StaticClass(), FTransform::Identity, SpawnParameters);
			AirRoute->InitializeRoute(TEXT("Air"), 0.0f, Points);
		}
	}

	if (!Level.Props.IsEmpty())
	{
		UE_LOG(LogTD, Warning, TEXT("Custom level: %d props are not drawn yet (no prop set in the era theme)"),
			Level.Props.Num());
	}
}
