#include "Core/TDGameUserSettings.h"

#include "Engine/Engine.h"

UTDGameUserSettings* UTDGameUserSettings::Get()
{
	return GEngine ? Cast<UTDGameUserSettings>(GEngine->GetGameUserSettings()) : nullptr;
}
