#include "Systems/TDProgressSubsystem.h"

#include "Core/TDProjectSettings.h"
#include "Data/TDEraData.h"
#include "Data/TDLevelData.h"
#include "Data/TDTutorialData.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/TDProgressSaveGame.h"
#include "TowerDefense.h"

namespace TDProgress
{
	const TCHAR* SlotName = TEXT("Progress");
	constexpr int32 UserIndex = 0;
	constexpr int32 MaxStars = 3;
}

void UTDProgressSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	for (const TSoftObjectPtr<UTDEraData>& Era : GetDefault<UTDProjectSettings>()->Eras)
	{
		if (UTDEraData* LoadedEra = Era.LoadSynchronous())
		{
			Eras.Add(LoadedEra);
		}
	}
	LoadProgress();
}

int32 UTDProgressSubsystem::GetLevelStars(const UTDLevelData* Level) const
{
	return IsValid(Level) ? Progress->LevelStars.FindRef(Level->GetFName()) : 0;
}

bool UTDProgressSubsystem::IsLevelWon(const UTDLevelData* Level) const
{
	return IsValid(Level) && Progress->LevelStars.Contains(Level->GetFName());
}

bool UTDProgressSubsystem::IsLevelUnlocked(const UTDLevelData* Level) const
{
	int32 EraIndex = INDEX_NONE;
	int32 LevelIndex = INDEX_NONE;
	if (!FindLevel(Level, EraIndex, LevelIndex))
	{
		return false;
	}

	if (LevelIndex > 0)
	{
		return IsLevelWon(Eras[EraIndex]->Levels[LevelIndex - 1]);
	}
	if (EraIndex == 0)
	{
		return true;
	}

	// First level of an era: the previous era must be finished.
	const UTDEraData* PreviousEra = Eras[EraIndex - 1];
	return !PreviousEra->Levels.IsEmpty() && IsLevelWon(PreviousEra->Levels.Last());
}

UTDLevelData* UTDProgressSubsystem::GetNextLevel(const UTDLevelData* Level) const
{
	int32 EraIndex = INDEX_NONE;
	int32 LevelIndex = INDEX_NONE;
	if (!FindLevel(Level, EraIndex, LevelIndex))
	{
		return nullptr;
	}

	if (Eras[EraIndex]->Levels.IsValidIndex(LevelIndex + 1))
	{
		return Eras[EraIndex]->Levels[LevelIndex + 1];
	}
	for (int32 NextEra = EraIndex + 1; NextEra < Eras.Num(); ++NextEra)
	{
		if (!Eras[NextEra]->Levels.IsEmpty())
		{
			return Eras[NextEra]->Levels[0];
		}
	}
	return nullptr;
}

void UTDProgressSubsystem::RecordVictory(const UTDLevelData* Level, int32 Stars)
{
	// Only campaign levels count: not the test map, not the player's own levels.
	int32 EraIndex = INDEX_NONE;
	int32 LevelIndex = INDEX_NONE;
	if (!IsValid(Level) || !FindLevel(Level, EraIndex, LevelIndex))
	{
		return;
	}

	const int32 Best = FMath::Max(GetLevelStars(Level), FMath::Clamp(Stars, 1, TDProgress::MaxStars));
	Progress->LevelStars.Add(Level->GetFName(), Best);
	UE_LOG(LogTD, Log, TEXT("Level %s won with %d stars (best %d)"), *Level->GetName(), Stars, Best);
	SaveProgress();
}

void UTDProgressSubsystem::UnlockAll()
{
	for (const UTDEraData* Era : Eras)
	{
		for (const UTDLevelData* Level : Era->Levels)
		{
			if (IsValid(Level) && !IsLevelWon(Level))
			{
				Progress->LevelStars.Add(Level->GetFName(), 0);
			}
		}
	}
	SaveProgress();
}

void UTDProgressSubsystem::SetLevelStars(const UTDLevelData* Level, int32 Stars)
{
	if (!IsValid(Level))
	{
		return;
	}

	if (Stars <= 0)
	{
		Progress->LevelStars.Remove(Level->GetFName());
	}
	else
	{
		Progress->LevelStars.Add(Level->GetFName(), FMath::Min(Stars, TDProgress::MaxStars));
	}
	SaveProgress();
}

void UTDProgressSubsystem::ResetProgress()
{
	Progress->LevelStars.Reset();
	Progress->CompletedTutorials.Reset();
	SaveProgress();
}

bool UTDProgressSubsystem::IsTutorialCompleted(const UTDTutorialData* Tutorial) const
{
	return IsValid(Tutorial) && Progress->CompletedTutorials.Contains(Tutorial->GetFName());
}

void UTDProgressSubsystem::MarkTutorialCompleted(const UTDTutorialData* Tutorial)
{
	if (IsValid(Tutorial))
	{
		Progress->CompletedTutorials.Add(Tutorial->GetFName());
		SaveProgress();
	}
}

void UTDProgressSubsystem::ForgetTutorial(const UTDTutorialData* Tutorial)
{
	if (IsValid(Tutorial))
	{
		Progress->CompletedTutorials.Remove(Tutorial->GetFName());
		SaveProgress();
	}
}

FString UTDProgressSubsystem::DescribeProgress() const
{
	FString Text;
	for (const UTDEraData* Era : Eras)
	{
		Text += Era->GetName() + TEXT(":");
		for (const UTDLevelData* Level : Era->Levels)
		{
			if (!IsValid(Level))
			{
				continue;
			}
			const FString State = !IsLevelUnlocked(Level) ? TEXT("locked")
				: IsLevelWon(Level)                     ? FString::Printf(TEXT("%d stars"), GetLevelStars(Level))
														: TEXT("open");
			Text += FString::Printf(TEXT(" %s=%s"), *Level->GetName(), *State);
		}
		Text += TEXT("\n");
	}
	return Text;
}

void UTDProgressSubsystem::LoadProgress()
{
	if (UGameplayStatics::DoesSaveGameExist(TDProgress::SlotName, TDProgress::UserIndex))
	{
		Progress =
			Cast<UTDProgressSaveGame>(UGameplayStatics::LoadGameFromSlot(TDProgress::SlotName, TDProgress::UserIndex));
	}
	if (!Progress)
	{
		Progress = Cast<UTDProgressSaveGame>(UGameplayStatics::CreateSaveGameObject(UTDProgressSaveGame::StaticClass()));
		return;
	}

	if (Progress->Version > UTDProgressSaveGame::CurrentVersion)
	{
		UE_LOG(LogTD, Warning, TEXT("Progress was saved by a newer game version (%d); reading what is known"),
			Progress->Version);
	}
	// Migrations from older versions go here. Version 2 only added CompletedTutorials (empty by default).
	Progress->Version = UTDProgressSaveGame::CurrentVersion;
}

void UTDProgressSubsystem::SaveProgress()
{
	if (!UGameplayStatics::SaveGameToSlot(Progress, TDProgress::SlotName, TDProgress::UserIndex))
	{
		UE_LOG(LogTD, Error, TEXT("Could not save progress"));
	}
	OnProgressChanged.Broadcast();
}

UTDEraData* UTDProgressSubsystem::FindEraOfLevel(const UTDLevelData* Level) const
{
	int32 EraIndex = INDEX_NONE;
	int32 LevelIndex = INDEX_NONE;
	return FindLevel(Level, EraIndex, LevelIndex) ? Eras[EraIndex].Get() : nullptr;
}

bool UTDProgressSubsystem::FindLevel(const UTDLevelData* Level, int32& OutEraIndex, int32& OutLevelIndex) const
{
	for (int32 EraIndex = 0; EraIndex < Eras.Num(); ++EraIndex)
	{
		const int32 LevelIndex = Eras[EraIndex]->Levels.IndexOfByKey(Level);
		if (LevelIndex != INDEX_NONE)
		{
			OutEraIndex = EraIndex;
			OutLevelIndex = LevelIndex;
			return true;
		}
	}
	return false;
}
