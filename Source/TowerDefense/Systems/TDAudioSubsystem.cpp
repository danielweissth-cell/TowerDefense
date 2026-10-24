#include "Systems/TDAudioSubsystem.h"

#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Components/AudioComponent.h"
#include "Core/TDProjectSettings.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDAudioData.h"
#include "Data/TDEraData.h"
#include "Enemies/TDEnemyBase.h"
#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "Systems/TDProgressSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "Systems/TDWaveSubsystem.h"
#include "TowerDefense.h"

void UTDAudioSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	AudioData = GetDefault<UTDProjectSettings>()->AudioData.LoadSynchronous();
	if (!AudioData)
	{
		UE_LOG(LogTD, Warning, TEXT("Audio Data is not set in Project Settings -> TD"));
	}

	if (ATDGameState* GameState = InWorld.GetGameState<ATDGameState>())
	{
		LastLives = GameState->GetLives();
		GameState->OnLivesChanged.AddDynamic(this, &ThisClass::HandleLivesChanged);
		GameState->OnGoldRewarded.AddDynamic(this, &ThisClass::HandleGoldRewarded);
		GameState->OnMatchEnded.AddDynamic(this, &ThisClass::HandleMatchEnded);
	}

	if (ATDGameMode* GameMode = InWorld.GetAuthGameMode<ATDGameMode>())
	{
		GameMode->OnTowerBuilt.AddUObject(this, &ThisClass::HandleTowerBuilt);
		GameMode->OnTowerUpgraded.AddUObject(this, &ThisClass::HandleTowerUpgraded);
		GameMode->OnTowerSold.AddUObject(this, &ThisClass::HandleTowerSold);
	}

	if (UTDWaveSubsystem* WaveSubsystem = InWorld.GetSubsystem<UTDWaveSubsystem>())
	{
		WaveSubsystem->OnWaveStarted.AddUObject(this, &ThisClass::HandleWaveStarted);
	}

	if (UTDSpawnSubsystem* SpawnSubsystem = InWorld.GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->OnEnemyKilled.AddUObject(this, &ThisClass::HandleEnemyKilled);
	}

	StartMusic();
}

void UTDAudioSubsystem::PlaySound(USoundBase* Sound, bool bVaryPitch) const
{
	if (!Sound)
	{
		return;
	}

	const float Variation = (bVaryPitch && AudioData) ? AudioData->PitchVariation : 0.0f;
	UGameplayStatics::PlaySound2D(this, Sound, 1.0f, 1.0f + FMath::FRandRange(-Variation, Variation));
}

void UTDAudioSubsystem::ToggleMusic()
{
	if (IsValid(Music) && Music->IsPlaying())
	{
		Music->Stop();
	}
	else if (IsValid(Music))
	{
		Music->Play();
	}
}

void UTDAudioSubsystem::StartMusic()
{
	if (!AudioData)
	{
		return;
	}

	USoundBase* Track = AudioData->MenuMusic;
	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorld()->GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	if (LevelData)
	{
		const UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
		const UTDEraData* Era = Progress ? Progress->FindEraOfLevel(LevelData) : nullptr;
		if (!Era)
		{
			const UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
			Era = CustomLevels ? CustomLevels->FindEraOfRuntimeLevel(LevelData) : nullptr;
		}
		Track = Era ? Era->BattleMusic.Get() : nullptr;
	}
	if (!Track)
	{
		return;
	}

	// A UI sound keeps playing while the game is paused (pause menu, match result).
	Music = UGameplayStatics::CreateSound2D(this, Track, 1.0f, 1.0f, 0.0f, nullptr, false, /*bAutoDestroy*/ false);
	if (IsValid(Music))
	{
		Music->bIsUISound = true;
		Music->FadeIn(AudioData->MusicFadeInSeconds);
	}
}

bool UTDAudioSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTDAudioSubsystem::HandleWaveStarted(int32 WaveIndex)
{
	if (AudioData)
	{
		PlaySound(AudioData->WaveStartSound, false);
	}
}

void UTDAudioSubsystem::HandleLivesChanged(int32 Lives)
{
	if (AudioData && Lives < LastLives)
	{
		PlaySound(AudioData->CastleHitSound);
	}
	LastLives = Lives;
}

void UTDAudioSubsystem::HandleGoldRewarded(int32 Amount, FVector WorldLocation)
{
	if (AudioData)
	{
		PlaySound(AudioData->GoldRewardSound);
	}
}

void UTDAudioSubsystem::HandleMatchEnded(ETDMatchResult Result)
{
	if (!AudioData)
	{
		return;
	}

	if (IsValid(Music))
	{
		Music->FadeOut(AudioData->MusicFadeOutSeconds, 0.0f);
	}

	// The match end pauses the world: a UI sound still plays while paused.
	USoundBase* Sound = Result == ETDMatchResult::Victory ? AudioData->VictorySound : AudioData->DefeatSound;
	if (Sound)
	{
		UGameplayStatics::PlaySound2D(this, Sound, 1.0f, 1.0f, 0.0f, nullptr, nullptr, /*bIsUISound*/ true);
	}
}

void UTDAudioSubsystem::HandleEnemyKilled(ATDEnemyBase* Enemy, const FTDDamageInfo& KillingBlow)
{
	if (IsValid(Enemy))
	{
		PlaySound(Enemy->GetDeathSound());
	}
}

void UTDAudioSubsystem::HandleTowerBuilt(ATDTowerBase* Tower)
{
	if (AudioData)
	{
		PlaySound(AudioData->BuildSound, false);
	}
}

void UTDAudioSubsystem::HandleTowerUpgraded(ATDTowerBase* Tower)
{
	if (AudioData)
	{
		PlaySound(AudioData->UpgradeSound, false);
	}
}

void UTDAudioSubsystem::HandleTowerSold(ATDTowerBase* Tower)
{
	if (AudioData)
	{
		PlaySound(AudioData->SellSound, false);
	}
}
