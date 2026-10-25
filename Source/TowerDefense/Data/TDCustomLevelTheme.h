#pragma once

#include "CoreMinimal.h"
#include "TDCustomLevelTheme.generated.h"

class UStaticMesh;
class UTexture2D;

/** One road tile and the board sides its road leaves through when not turned (yaw 0). */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDRoadTile
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UStaticMesh> Mesh;

	/** +X side: toward the headquarters end of the board. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	bool bNorth = false;

	/** +Y side. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	bool bEast = false;

	/** -X side. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	bool bSouth = false;

	/** -Y side. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	bool bWest = false;
};

/** One piece of the headquarters: meshes stacked bottom to top at an offset from its cell center. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDHeadquartersPiece
{
	GENERATED_BODY()

	/** From the headquarters cell center, cm. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FVector2D Offset = FVector2D::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	float Yaw = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0.01"))
	float Scale = 1.0f;

	/** Height of the bottom of the stack, cm. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	float BaseHeight = 0.0f;

	/** Bottom to top; each stands on the top of the previous one's bounds. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<TObjectPtr<UStaticMesh>> Stack;
};

/** A decoration the player can put on a cell in the level editor (a tree, a house...). */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDCustomPropType
{
	GENERATED_BODY()

	/** Kept in the saved level (FTDCustomProp::PropId): do not rename once players may have used it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FName Id;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UStaticMesh> Mesh;

	/** Fits the model into one cell. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0.01"))
	float Scale = 1.0f;

	/** Shown on its button in the editor palette. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UTexture2D> Icon;
};

/**
 * How a player-made level of an era looks: ground and road tiles, the ground around the board, the headquarters.
 * The same tiles and heights as the era's campaign maps. Visual only.
 */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDCustomLevelTheme
{
	GENERATED_BODY()

	/** Solid tile under every cell (none on bare ground). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UStaticMesh> GroundMesh;

	/** Height of the ground tile pivot, cm (a tile whose top is the ground sits below zero). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	float GroundHeight = 0.0f;

	/** Flat tile laid over the ground on every cell (asphalt, red ground); none = the ground tile shows. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UStaticMesh> OverlayMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	float OverlayHeight = 0.0f;

	/** Road tiles: one per shape (straight, corner, split, crossing, end); turned to fit the road. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FTDRoadTile> RoadTiles;

	/** Used instead of the straight tile where a road enters the board; empty = the straight tile. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	FTDRoadTile RoadStartTile;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	float RoadHeight = 0.0f;

	/** True if road cells still get the ground and overlay tiles under the road (flat roads laid on top). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	bool bGroundUnderRoads = true;

	/** Scale of the tiles (their models are 1 m wide, a cell is 2 m). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0.01"))
	float TileScale = 2.0f;

	/** Place every mesh by the center of its bounds (models whose pivot is not at their center). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	bool bCenterMeshes = false;

	/** Ground around the board, stretched over wide strips. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TObjectPtr<UStaticMesh> OuterGroundMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	float OuterGroundHeight = 0.0f;

	/** Vertical scale of the outer ground strips. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level", meta = (ClampMin = "0.01"))
	float OuterGroundScaleZ = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FTDHeadquartersPiece> HeadquartersPieces;

	/** Decorations of the editor palette, in its order. Each blocks its cell for towers by its collision. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Custom Level")
	TArray<FTDCustomPropType> Props;

	/** Decoration of the set with this id, nullptr if none. */
	const FTDCustomPropType* FindProp(const FName& Id) const
	{
		return Props.FindByPredicate([&Id](const FTDCustomPropType& Prop) { return Prop.Id == Id; });
	}
};
