#pragma once

#include "CoreMinimal.h"
#include "TDTowerPart.generated.h"

class UStaticMesh;

/** One piece of a tower body. Pieces stand on each other, bottom to top. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDTowerPart
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	TObjectPtr<UStaticMesh> Mesh;

	/** Multiplies the tower's BodyScale: models from different packs come in different sizes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower", meta = (ClampMin = "0.01"))
	float Scale = 1.0f;

	/** Extra shift, cm. The part is already placed by its bounds (bottom on the stack, centered), so usually zero. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Tower")
	FVector Offset = FVector::ZeroVector;
};
