#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TDDamageInfo.generated.h"

/** Everything about one hit. Damage is always passed as this struct, never as a bare float. */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDDamageInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TD|Damage", meta = (ClampMin = "0"))
	float Amount = 0.0f;

	/** Damage.* tag; resistances will be looked up by it. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TD|Damage", meta = (Categories = "Damage"))
	FGameplayTag DamageType;

	/** Tower (or other actor) that dealt the damage. May be gone by the time the hit lands. */
	UPROPERTY(BlueprintReadWrite, Category = "TD|Damage")
	TWeakObjectPtr<AActor> DamageCauser;
};
