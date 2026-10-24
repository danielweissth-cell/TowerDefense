#include "Systems/TDCustomLevelSubsystem.h"

#include "Core/TDProjectSettings.h"
#include "Data/TDEraData.h"
#include "Data/TDLevelData.h"
#include "Kismet/GameplayStatics.h"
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

bool UTDCustomLevelSubsystem::CreateLevel(int32 Slot, UTDEraData* Era)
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
		Text += FString::Printf(TEXT("%d: '%s' %s, roads %d (%d cells), HQ %s, props %d, waves %d, gold %d, lives %d\n"),
			Slot, *Level.Name.ToString(), *GetNameSafe(Level.Era), Level.Roads.Num(), RoadCells,
			*Level.HeadquartersCell.ToString(), Level.Props.Num(), Level.Waves.Num(), Level.StartingGold,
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
