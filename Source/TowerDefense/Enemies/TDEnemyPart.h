#pragma once

#include "CoreMinimal.h"
#include "TDEnemyPart.generated.h"

class UStaticMesh;

/** Extra model attached to an enemy's main mesh (a rider on a horse). Visual only. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDEnemyPart
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	TObjectPtr<UStaticMesh> Mesh;

	/** Placement relative to the enemy's main mesh. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Enemy")
	FTransform Transform;
};
