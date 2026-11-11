#include "Systems/TDEraLookSubsystem.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDEraData.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/GameInstance.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/SkyLight.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "TowerDefense.h"

namespace TDEraLook
{
	/** Above the map's own post process volume, so the era's settings win where they are set. */
	constexpr float VolumePriority = 10.0f;
}

void UTDEraLookSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(InWorld.GetWorldSettings());
	const UTDCustomLevelSubsystem* CustomLevels = InWorld.GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const UTDEraData* Era = WorldSettings && CustomLevels ? CustomLevels->FindEraOfLevelData(WorldSettings->GetLevelData()) : nullptr;
	if (Era)
	{
		ApplyLook(Era->Look);
	}
}

bool UTDEraLookSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDEraLookSubsystem::ApplyLook(const FTDEraLook& Look)
{
	if (!Look.bApply)
	{
		return;
	}
	UWorld* World = GetWorld();

	for (ADirectionalLight* Sun : TActorRange<ADirectionalLight>(World))
	{
		UDirectionalLightComponent* Light = CastChecked<UDirectionalLightComponent>(Sun->GetLightComponent());
		Light->SetWorldRotation(Look.SunRotation);
		Light->SetIntensity(Look.SunIntensity);
		Light->SetUseTemperature(true);
		Light->SetTemperature(Look.SunTemperature);
		Light->SetLightColor(Look.SunTint);
	}

	for (ASkyLight* Sky : TActorRange<ASkyLight>(World))
	{
		USkyLightComponent* Light = Sky->GetLightComponent();
		Light->SetIntensity(Look.SkyLightIntensity);
		Light->SetLightColor(Look.SkyLightColor);
	}

	for (TObjectIterator<USkyAtmosphereComponent> It; It; ++It)
	{
		if (It->GetWorld() == World)
		{
			It->SetRayleighScattering(Look.SkyColor);
		}
	}

	AExponentialHeightFog* Fog = TActorIterator<AExponentialHeightFog>(World) ? *TActorIterator<AExponentialHeightFog>(World) : nullptr;
	if (!Fog && Look.bFog)
	{
		Fog = World->SpawnActor<AExponentialHeightFog>();
	}
	if (Fog)
	{
		UExponentialHeightFogComponent* FogComponent = Fog->GetComponent();
		FogComponent->SetVisibility(Look.bFog);
		FogComponent->SetFogDensity(Look.FogDensity);
		FogComponent->SetFogHeightFalloff(Look.FogHeightFalloff);
		FogComponent->SetFogInscatteringColor(Look.FogColor);
		FogComponent->SetStartDistance(Look.FogStartDistance);
		FogComponent->SetFogMaxOpacity(Look.FogMaxOpacity);
	}

	// The sky light keeps the sky it captured until told to capture again.
	for (ASkyLight* Sky : TActorRange<ASkyLight>(World))
	{
		Sky->GetLightComponent()->RecaptureSky();
	}

	if (!IsValid(LookVolume))
	{
		LookVolume = World->SpawnActor<APostProcessVolume>();
		LookVolume->bUnbound = true;
		LookVolume->Priority = TDEraLook::VolumePriority;
	}
	LookVolume->Settings = Look.PostProcess;
}
