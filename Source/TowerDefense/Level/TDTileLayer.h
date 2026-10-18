#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDTileLayer.generated.h"

class UInstancedStaticMeshComponent;
class UStaticMesh;

/**
 * Ground tiles and decorations of a level drawn as instances: one instanced component (one draw call) per mesh,
 * so hundreds of tiles stay cheap on the phone. Filled in the editor by the level builder script.
 */
UCLASS()
class TOWERDEFENSE_API ATDTileLayer : public AActor
{
	GENERATED_BODY()

public:
	ATDTileLayer();

	/** Removes every tile. */
	UFUNCTION(BlueprintCallable, Category = "TD|Level")
	void ClearTiles();

	/** Adds one instance of Mesh at a world transform. */
	UFUNCTION(BlueprintCallable, Category = "TD|Level")
	void AddTile(UStaticMesh* Mesh, const FTransform& WorldTransform);

	/** Number of instances of all meshes (for the builder's log). */
	UFUNCTION(BlueprintPure, Category = "TD|Level")
	int32 GetTileCount() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Level")
	TObjectPtr<USceneComponent> Root;

private:
	/** One component per mesh, created by AddTile and saved with the level. */
	UPROPERTY()
	TArray<TObjectPtr<UInstancedStaticMeshComponent>> TileComponents;
};
