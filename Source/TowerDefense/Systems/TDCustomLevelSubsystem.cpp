#include "Systems/TDCustomLevelSubsystem.h"

#include "Core/TDProjectSettings.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDEraData.h"
#include "Data/TDLevelData.h"
#include "Kismet/GameplayStatics.h"
#include "Level/TDCustomLevelBuilder.h"
#include "Systems/TDCustomLevelsSaveGame.h"
#include "Systems/TDProgressSubsystem.h"
#include "TowerDefense.h"

namespace TDCustomLevels
{
	const TCHAR* SlotName = TEXT("CustomLevels");
	constexpr int32 UserIndex = 0;
}

void UTDCustomLevelSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	// The progress subsystem loads the eras the custom levels point to.
	Collection.InitializeDependency<UTDProgressSubsystem>();
	LoadLevels();

	PostWorldInitializationHandle =
		FWorldDelegates::OnPostWorldInitialization.AddUObject(this, &ThisClass::HandlePostWorldInitialization);
	WorldInitializedActorsHandle =
		FWorldDelegates::OnWorldInitializedActors.AddUObject(this, &ThisClass::HandleWorldInitializedActors);
}

void UTDCustomLevelSubsystem::Deinitialize()
{
	FWorldDelegates::OnPostWorldInitialization.Remove(PostWorldInitializationHandle);
	FWorldDelegates::OnWorldInitializedActors.Remove(WorldInitializedActorsHandle);

	Super::Deinitialize();
}

bool UTDCustomLevelSubsystem::PlayLevel(int32 Slot, bool bFromEditor)
{
	const TSoftObjectPtr<UWorld>& Map = GetDefault<UTDProjectSettings>()->CustomLevelMap;
	if (!IsSlotUsed(Slot) || Map.IsNull())
	{
		UE_LOG(LogTD, Error, TEXT("PlayLevel: slot %d is empty or CustomLevelMap is not set"), Slot);
		return false;
	}

	PlayingSlot = Slot;
	bIsEditing = false;
	bIsTestPlay = bFromEditor;
	bReturnToMyLevels = true;
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, Map);
	return true;
}

bool UTDCustomLevelSubsystem::EditLevel(int32 Slot)
{
	const UTDProjectSettings* Settings = GetDefault<UTDProjectSettings>();
	if (!IsSlotUsed(Slot) || Settings->CustomLevelMap.IsNull() || Settings->CustomLevelEditorGameMode.IsNull())
	{
		UE_LOG(LogTD, Error, TEXT("EditLevel: slot %d is empty or the custom level map / editor game mode is not set"), Slot);
		return false;
	}

	PlayingSlot = Slot;
	bIsEditing = true;
	bIsTestPlay = false;
	bReturnToMyLevels = true;
	const FString Options = FString::Printf(TEXT("game=%s"), *Settings->CustomLevelEditorGameMode.ToString());
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, Settings->CustomLevelMap, true, Options);
	return true;
}

UTDEraData* UTDCustomLevelSubsystem::FindEraOfRuntimeLevel(const UTDLevelData* LevelData) const
{
	const FTDCustomLevel* Level = GetLevel(PlayingSlot);
	return LevelData && LevelData == RuntimeLevelData && Level ? Level->Era.Get() : nullptr;
}

UTDEraData* UTDCustomLevelSubsystem::FindEraOfLevelData(const UTDLevelData* LevelData) const
{
	if (!LevelData)
	{
		return nullptr;
	}

	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	UTDEraData* Era = Progress ? Progress->FindEraOfLevel(LevelData) : nullptr;
	return Era ? Era : FindEraOfRuntimeLevel(LevelData);
}

bool UTDCustomLevelSubsystem::IsCustomLevelWorld(const UWorld* World) const
{
	const ATDWorldSettings* WorldSettings = World ? Cast<ATDWorldSettings>(World->GetWorldSettings()) : nullptr;
	return World && World->IsGameWorld() && World->GetGameInstance() == GetGameInstance() && WorldSettings
		&& WorldSettings->IsCustomLevelMap();
}

void UTDCustomLevelSubsystem::HandlePostWorldInitialization(UWorld* World, const UWorld::InitializationValues Values)
{
	if (!IsCustomLevelWorld(World))
	{
		return;
	}

	const FTDCustomLevel* Level = GetLevel(PlayingSlot);
	RuntimeLevelData = Level ? FTDCustomLevelBuilder::CreateLevelData(this, *Level) : nullptr;
	if (!RuntimeLevelData)
	{
		UE_LOG(LogTD, Error, TEXT("Custom level map opened without a playable slot (%d)"), PlayingSlot);
		return;
	}
	ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(World->GetWorldSettings());
	WorldSettings->SetRuntimeLevelData(RuntimeLevelData);
	WorldSettings->SetRuntimeGrid(FTDCustomLevelBuilder::GetGridOrigin(*Level), Level->GridSize);
}

void UTDCustomLevelSubsystem::HandleWorldInitializedActors(const FActorsInitializedParams& Params)
{
	const FTDCustomLevel* Level = GetLevel(PlayingSlot);
	// In the editor the level editor subsystem builds the map, and rebuilds it after every change.
	if (IsCustomLevelWorld(Params.World) && RuntimeLevelData && Level && !bIsEditing)
	{
		FTDCustomLevelBuilder::BuildWorld(Params.World, *Level, true);
	}
}

int32 UTDCustomLevelSubsystem::GetSlotCount() const
{
	return GetDefault<UTDProjectSettings>()->CustomLevelSlots;
}

const FTDCustomLevel* UTDCustomLevelSubsystem::GetLevel(int32 Slot) const
{
	return SaveGame->Levels.IsValidIndex(Slot) ? &SaveGame->Levels[Slot] : nullptr;
}

bool UTDCustomLevelSubsystem::IsSlotUsed(int32 Slot) const
{
	const FTDCustomLevel* Level = GetLevel(Slot);
	return Level && Level->IsUsed();
}

bool UTDCustomLevelSubsystem::ReturnToEditor()
{
	return bIsTestPlay && EditLevel(PlayingSlot);
}

bool UTDCustomLevelSubsystem::ConsumeReturnToMyLevels()
{
	const bool bResult = bReturnToMyLevels;
	bReturnToMyLevels = false;
	return bResult;
}

bool UTDCustomLevelSubsystem::CreateLevel(int32 Slot, UTDEraData* Era, const FIntPoint& GridSize)
{
	if (!SaveGame->Levels.IsValidIndex(Slot) || !IsValid(Era) || Era->Levels.IsEmpty() || !IsValid(Era->Levels[0]))
	{
		UE_LOG(LogTD, Error, TEXT("CreateLevel: bad slot %d or era %s"), Slot, *GetNameSafe(Era));
		return false;
	}

	FTDCustomLevel Level;
	Level.Era = Era;
	Level.StartingGold = Era->Levels[0]->StartingGold;
	Level.StartingLives = Era->Levels[0]->StartingLives;
	Level.Waves = Era->Levels[0]->Waves;
	Level.GridSize = GridSize == FIntPoint::ZeroValue ? GetDefault<UTDProjectSettings>()->CustomLevelGridSize : GridSize;
	return SaveLevel(Slot, Level);
}

bool UTDCustomLevelSubsystem::SaveLevel(int32 Slot, const FTDCustomLevel& Level)
{
	if (!SaveGame->Levels.IsValidIndex(Slot))
	{
		UE_LOG(LogTD, Error, TEXT("SaveLevel: slot %d is out of range"), Slot);
		return false;
	}

	SaveGame->Levels[Slot] = Level;
	SaveLevels();
	return true;
}

void UTDCustomLevelSubsystem::DeleteLevel(int32 Slot)
{
	if (SaveGame->Levels.IsValidIndex(Slot))
	{
		SaveGame->Levels[Slot] = FTDCustomLevel();
		SaveLevels();
	}
}

bool UTDCustomLevelSubsystem::IsEditorUnlocked() const
{
	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!Progress || Progress->GetEras().IsEmpty())
	{
		return false;
	}

	for (const UTDEraData* Era : Progress->GetEras())
	{
		for (const UTDLevelData* Level : Era->Levels)
		{
			if (!Progress->IsLevelWon(Level))
			{
				return false;
			}
		}
	}
	return true;
}

FString UTDCustomLevelSubsystem::DescribeSlots() const
{
	FString Text = FString::Printf(TEXT("Level editor %s\n"), IsEditorUnlocked() ? TEXT("open") : TEXT("locked"));
	for (int32 Slot = 0; Slot < SaveGame->Levels.Num(); ++Slot)
	{
		const FTDCustomLevel& Level = SaveGame->Levels[Slot];
		if (!Level.IsUsed())
		{
			Text += FString::Printf(TEXT("%d: empty\n"), Slot);
			continue;
		}

		int32 RoadCells = 0;
		for (const FTDCustomRoad& Road : Level.Roads)
		{
			RoadCells += Road.Cells.Num();
		}
		Text += FString::Printf(TEXT("%d: '%s' %s %dx%d, roads %d (%d cells), HQ %s/%d, props %d, waves %d, gold %d, lives %d\n"),
			Slot, *Level.Name.ToString(), *GetNameSafe(Level.Era), Level.GridSize.X, Level.GridSize.Y, Level.Roads.Num(), RoadCells,
			*Level.HeadquartersCell.ToString(), Level.HeadquartersQuarterTurns * 90, Level.Props.Num(), Level.Waves.Num(), Level.StartingGold,
			Level.StartingLives);
	}
	return Text;
}

void UTDCustomLevelSubsystem::LoadLevels()
{
	if (UGameplayStatics::DoesSaveGameExist(TDCustomLevels::SlotName, TDCustomLevels::UserIndex))
	{
		SaveGame = Cast<UTDCustomLevelsSaveGame>(
			UGameplayStatics::LoadGameFromSlot(TDCustomLevels::SlotName, TDCustomLevels::UserIndex));
	}
	if (!SaveGame)
	{
		SaveGame = Cast<UTDCustomLevelsSaveGame>(
			UGameplayStatics::CreateSaveGameObject(UTDCustomLevelsSaveGame::StaticClass()));
	}
	else if (SaveGame->Version > UTDCustomLevelsSaveGame::CurrentVersion)
	{
		UE_LOG(LogTD, Warning, TEXT("Custom levels were saved by a newer game version (%d); reading what is known"),
			SaveGame->Version);
	}
	// Version 2 added GridSize; older levels keep its default, the size the campaign maps have.
	SaveGame->Version = UTDCustomLevelsSaveGame::CurrentVersion;

	// The slot count may have changed in the settings: never drop a saved level, only add empty slots.
	SaveGame->Levels.SetNum(FMath::Max(SaveGame->Levels.Num(), GetSlotCount()));
}

void UTDCustomLevelSubsystem::SaveLevels()
{
	if (!UGameplayStatics::SaveGameToSlot(SaveGame, TDCustomLevels::SlotName, TDCustomLevels::UserIndex))
	{
		UE_LOG(LogTD, Error, TEXT("Could not save custom levels"));
	}
	OnCustomLevelsChanged.Broadcast();
}
