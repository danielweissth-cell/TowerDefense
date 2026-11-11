#pragma once

#include "CoreMinimal.h"
#include "Engine/Scene.h"
#include "TDEraLook.generated.h"

/**
 * Mood of an era's levels, applied to the map when it starts (UTDEraLookSubsystem): sun, sky light, sky color, fog and
 * post process. The same for the campaign maps and the player's own levels. Visual only.
 */
USTRUCT(BlueprintType)
struct TOWERDEFENSE_API FTDEraLook
{
	GENERATED_BODY()

	/** False keeps the lighting the map was saved with. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look")
	bool bApply = false;

	/** Direction of the sunlight: pitch is the height above the horizon (negative), yaw where the shadows point. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sun")
	FRotator SunRotation = FRotator(-50.0f, 30.0f, 0.0f);

	/** Lux. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sun", meta = (ClampMin = "0"))
	float SunIntensity = 10.0f;

	/** Kelvin: lower is warmer (sunrise 3500), higher is colder (noon 6000). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sun", meta = (ClampMin = "1700", ClampMax = "12000"))
	float SunTemperature = 5200.0f;

	/** Extra tint over the temperature. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sun")
	FLinearColor SunTint = FLinearColor::White;

	/** Light of the sky in the shadows. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sky", meta = (ClampMin = "0"))
	float SkyLightIntensity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sky")
	FLinearColor SkyLightColor = FLinearColor::White;

	/** Color of the sky (atmosphere Rayleigh scattering): blue by day, violet on an alien planet. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Sky")
	FLinearColor SkyColor = FLinearColor(0.175287f, 0.409607f, 1.0f);

	/** Haze over the distance; the board under the camera stays clear. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Fog")
	bool bFog = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Fog", meta = (EditCondition = "bFog", ClampMin = "0"))
	float FogDensity = 0.02f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Fog", meta = (EditCondition = "bFog", ClampMin = "0.001"))
	float FogHeightFalloff = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Fog", meta = (EditCondition = "bFog"))
	FLinearColor FogColor = FLinearColor(0.45f, 0.55f, 0.7f);

	/** Cm from the camera where the fog starts. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Fog", meta = (EditCondition = "bFog", ClampMin = "0"))
	float FogStartDistance = 3000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Fog", meta = (EditCondition = "bFog", ClampMin = "0", ClampMax = "1"))
	float FogMaxOpacity = 1.0f;

	/** Color grading, bloom, vignette, ambient occlusion: the settings with their checkbox on replace the map's. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "TD|Look|Post Process")
	FPostProcessSettings PostProcess;
};
