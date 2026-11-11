#include "Core/TDCheatManager.h"

#include "Combat/TDDamageInfo.h"
#include "Combat/TDHealthComponent.h"
#include "Combat/TDStatusEffectComponent.h"
#include "Core/TDGameplayTags.h"
#include "Core/TDProjectSettings.h"
#include "Data/TDEraData.h"
#include "Data/TDLevelData.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Data/TDEnemyData.h"
#include "Enemies/TDEnemyBase.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Level/TDPath.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"
#include "Systems/TDAudioSubsystem.h"
#include "Systems/TDBuildGridSubsystem.h"
#include "Systems/TDCustomLevelRules.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "Systems/TDEraLookSubsystem.h"
#include "Systems/TDProgressSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "Systems/TDTutorialSubsystem.h"
#include "Systems/TDWaveSubsystem.h"
#include "TimerManager.h"
#include "Towers/TDBeamTower.h"
#include "Towers/TDChainTower.h"
#include "Towers/TDFieldTower.h"
#include "Towers/TDRailgunTower.h"
#include "Towers/TDTowerBase.h"
#include "TowerDefense.h"

namespace TDCheatManager
{
	constexpr float PathLineThickness = 8.0f;
	constexpr float ProgressMessageSeconds = 8.0f;
	constexpr float PathEndRadius = 40.0f;
	constexpr int32 PathEndSegments = 12;
	constexpr float HealthTextHeight = 120.0f;
	constexpr int32 RangeCircleSegments = 48;
	constexpr float RangeCircleThickness = 4.0f;
	/** Lifts debug lines above the ground so they are not hidden by it. */
	constexpr float DebugLineHeight = 10.0f;
	/** Cell outlines are drawn slightly smaller than the cell, so neighbors do not overlap. */
	constexpr float GridCellDrawFraction = 0.9f;
	/** TDPlayEffect plays effects this high above the ground, about the middle of an enemy. */
	constexpr float EffectHeight = 60.0f;
}

void UTDCheatManager::TDSpawnEnemies(int32 Count, const FString& EnemyName, float Interval)
{
	UTDEnemyData* EnemyData = FindDebugEnemy(EnemyName);
	if (!IsValid(EnemyData))
	{
		return;
	}

	for (int32 Index = 0; Index < Count; ++Index)
	{
		SpawnQueue.Add(EnemyData);
	}
	if (!SpawnQueue.IsEmpty() && !GetWorld()->GetTimerManager().IsTimerActive(SpawnTimerHandle))
	{
		const float Rate = Interval > 0.0f ? Interval : DebugSpawnInterval;
		GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this, &ThisClass::SpawnNextEnemy, Rate, true, 0.0f);
	}
}

void UTDCheatManager::TDEvasion(const FString& Mode)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	ETDChanceOverride Override = ETDChanceOverride::Normal;
	if (!SpawnSubsystem || !TDChanceOverride::Parse(Mode, Override))
	{
		UE_LOG(LogTD, Error, TEXT("TDEvasion: use always, never or normal"));
		return;
	}

	SpawnSubsystem->SetEvasionOverride(Override);
	UE_LOG(LogTD, Log, TEXT("TDEvasion: %s"), *Mode);
}

void UTDCheatManager::TDSecretBoss(const FString& Mode)
{
	UTDWaveSubsystem* Waves = GetWorld()->GetSubsystem<UTDWaveSubsystem>();
	ETDChanceOverride Override = ETDChanceOverride::Normal;
	if (!Waves || !TDChanceOverride::Parse(Mode, Override))
	{
		UE_LOG(LogTD, Error, TEXT("TDSecretBoss: use always, never or normal"));
		return;
	}

	Waves->SetSecretBossOverride(Override);
	UE_LOG(LogTD, Log, TEXT("TDSecretBoss: %s"), *Mode);
}

void UTDCheatManager::TDKillAllEnemies()
{
	SpawnQueue.Reset();
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);

	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->DespawnAllEnemies();
	}
}

void UTDCheatManager::TDSetLives(int32 Lives)
{
	if (ATDGameState* GameState = GetWorld()->GetGameState<ATDGameState>())
	{
		GameState->SetLives(Lives);
	}
}

void UTDCheatManager::TDAddGold(int32 Amount)
{
	if (ATDGameState* GameState = GetWorld()->GetGameState<ATDGameState>())
	{
		GameState->SetGold(GameState->GetGold() + Amount);
	}
}

void UTDCheatManager::TDStartNextWave()
{
	if (UTDWaveSubsystem* WaveSubsystem = GetWorld()->GetSubsystem<UTDWaveSubsystem>())
	{
		if (!WaveSubsystem->StartNextWave())
		{
			UE_LOG(LogTD, Log, TEXT("TDStartNextWave: a wave is running or no waves are left"));
		}
	}
}

void UTDCheatManager::TDSkipWave()
{
	TDKillAllEnemies();
	TDStartNextWave();
}

void UTDCheatManager::TDWin()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->EndMatch(ETDMatchResult::Victory);
	}
}

void UTDCheatManager::TDLose()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->EndMatch(ETDMatchResult::Defeat);
	}
}

void UTDCheatManager::TDSetGameSpeed(float GameSpeed)
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->SetGameSpeed(FMath::Max(GameSpeed, 0.1f));
	}
}

void UTDCheatManager::TDUnlockAll()
{
	if (UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>())
	{
		Progress->UnlockAll();
		TDShowProgress();
	}
}

void UTDCheatManager::TDResetProgress()
{
	if (UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>())
	{
		Progress->ResetProgress();
		TDShowProgress();
	}
}

void UTDCheatManager::TDSetStars(const FString& LevelName, int32 Stars)
{
	UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!Progress)
	{
		return;
	}

	for (const UTDEraData* Era : Progress->GetEras())
	{
		for (const UTDLevelData* Level : Era->Levels)
		{
			if (IsValid(Level) && Level->GetName().EndsWith(LevelName, ESearchCase::IgnoreCase))
			{
				Progress->SetLevelStars(Level, Stars);
				TDShowProgress();
				return;
			}
		}
	}
	UE_LOG(LogTD, Error, TEXT("TDSetStars: no level ends with '%s'"), *LevelName);
}

void UTDCheatManager::TDShowProgress()
{
	const UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!Progress)
	{
		return;
	}

	const FString Text = Progress->DescribeProgress();
	UE_LOG(LogTD, Log, TEXT("Progress:\n%s"), *Text);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, TDCheatManager::ProgressMessageSeconds, FColor::Yellow, Text);
	}
}

void UTDCheatManager::TDCustomShow()
{
	const UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	if (!CustomLevels)
	{
		return;
	}

	const FString Text = CustomLevels->DescribeSlots();
	UE_LOG(LogTD, Log, TEXT("Custom levels:\n%s"), *Text);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, TDCheatManager::ProgressMessageSeconds, FColor::Yellow, Text);
	}
}

void UTDCheatManager::TDCustomCreateTest(int32 Slot, int32 EraIndex)
{
	UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!CustomLevels || !Progress || !Progress->GetEras().IsValidIndex(EraIndex)
		|| !CustomLevels->CreateLevel(Slot, Progress->GetEras()[EraIndex]))
	{
		UE_LOG(LogTD, Error, TEXT("TDCustomCreateTest: bad slot %d or era %d"), Slot, EraIndex);
		return;
	}

	FTDCustomLevel Level = *CustomLevels->GetLevel(Slot);
	const FIntPoint GridSize = GetDefault<UTDProjectSettings>()->CustomLevelGridSize;
	const int32 MiddleY = GridSize.Y / 2;
	FTDCustomRoad& Road = Level.Roads.AddDefaulted_GetRef();
	for (int32 X = 0; X < GridSize.X - 1; ++X)
	{
		Road.Cells.Add(FIntPoint(X, MiddleY));
	}
	Level.HeadquartersCell = FIntPoint(GridSize.X - 1, MiddleY);
	Level.Name = FText::AsCultureInvariant(FString::Printf(TEXT("Test %d"), Slot + 1));
	Level.Waves = Level.Era->Levels[0]->Waves;
	CustomLevels->SaveLevel(Slot, Level);
	TDCustomShow();
}

void UTDCheatManager::TDCustomEdit(int32 Slot)
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->EditLevel(Slot);
	}
}

void UTDCheatManager::TDCustomResize(int32 Slot, int32 SizeX, int32 SizeY)
{
	UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	if (!CustomLevels || !CustomLevels->IsSlotUsed(Slot) || SizeX < 4 || SizeY < 4)
	{
		UE_LOG(LogTD, Error, TEXT("TDCustomResize: slot %d is empty or the size %dx%d is too small"), Slot, SizeX, SizeY);
		return;
	}

	FTDCustomLevel Level = *CustomLevels->GetLevel(Slot);
	const int32 Removed = FTDCustomLevelRules::Resize(Level, FIntPoint(SizeX, SizeY));
	CustomLevels->SaveLevel(Slot, Level);
	UE_LOG(LogTD, Log, TEXT("TDCustomResize: %d cells and decorations removed"), Removed);
	TDCustomShow();
}

void UTDCheatManager::TDCustomProps(int32 Slot)
{
	const UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const FTDCustomLevel* Level = CustomLevels ? CustomLevels->GetLevel(Slot) : nullptr;
	if (!Level || !Level->IsUsed())
	{
		UE_LOG(LogTD, Error, TEXT("TDCustomProps: slot %d is empty"), Slot);
		return;
	}

	FString Text = FString::Printf(TEXT("Decoration set of %s:"), *Level->Era->GetName());
	for (const FTDCustomPropType& PropType : Level->Era->CustomLevelTheme.Props)
	{
		Text += FString::Printf(TEXT(" %s (%s, x%.2f%s)"), *PropType.Id.ToString(), *GetNameSafe(PropType.Mesh),
			PropType.Scale, PropType.Icon ? TEXT("") : TEXT(", NO ICON"));
	}
	Text += FString::Printf(TEXT("\nSlot %d decorations (%d):"), Slot, Level->Props.Num());
	for (const FTDCustomProp& Prop : Level->Props)
	{
		Text += FString::Printf(TEXT(" %s@%s/%d"), *Prop.PropId.ToString(), *Prop.Cell.ToString(), Prop.QuarterTurns * 90);
	}
	UE_LOG(LogTD, Log, TEXT("%s"), *Text);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, TDCheatManager::ProgressMessageSeconds, FColor::Yellow, Text);
	}
}

void UTDCheatManager::TDCustomSetStats(int32 Slot, int32 Gold, int32 Lives)
{
	UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	if (!CustomLevels || !CustomLevels->IsSlotUsed(Slot) || Gold < 0 || Lives < 1)
	{
		UE_LOG(LogTD, Error, TEXT("TDCustomSetStats: slot %d is empty, or gold %d / lives %d is not allowed"), Slot, Gold, Lives);
		return;
	}

	FTDCustomLevel Level = *CustomLevels->GetLevel(Slot);
	Level.StartingGold = Gold;
	Level.StartingLives = Lives;
	CustomLevels->SaveLevel(Slot, Level);
	TDCustomShow();
}

void UTDCheatManager::TDCustomWaves(int32 Slot)
{
	const UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const FTDCustomLevel* Level = CustomLevels ? CustomLevels->GetLevel(Slot) : nullptr;
	if (!Level || !Level->IsUsed())
	{
		UE_LOG(LogTD, Error, TEXT("TDCustomWaves: slot %d is empty"), Slot);
		return;
	}

	FString Text = FString::Printf(TEXT("Slot %d waves (%d):"), Slot, Level->Waves.Num());
	for (int32 WaveIndex = 0; WaveIndex < Level->Waves.Num(); ++WaveIndex)
	{
		Text += FString::Printf(TEXT("\n%d:"), WaveIndex + 1);
		for (const FTDWaveGroup& Group : Level->Waves[WaveIndex].Groups)
		{
			Text += FString::Printf(TEXT(" [%s x%d every %.1fs after %.0fs road %s]"), *GetNameSafe(Group.Enemy), Group.Count,
				Group.SpawnInterval, Group.StartDelay, Group.PathId.IsNone() ? TEXT("any") : *Group.PathId.ToString());
		}
	}
	UE_LOG(LogTD, Log, TEXT("%s"), *Text);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, TDCheatManager::ProgressMessageSeconds, FColor::Yellow, Text);
	}
}

void UTDCheatManager::TDCustomPlay(int32 Slot)
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->PlayLevel(Slot);
	}
}

void UTDCheatManager::TDCustomDelete(int32 Slot)
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetWorld()->GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->DeleteLevel(Slot);
		TDCustomShow();
	}
}

void UTDCheatManager::TDFreeBuild()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->SetFreeBuild(!GameMode->IsFreeBuild());
		UE_LOG(LogTD, Log, TEXT("Free build %s"), GameMode->IsFreeBuild() ? TEXT("on") : TEXT("off"));
	}
}

void UTDCheatManager::TDShowPaths()
{
	bShowPaths = !bShowPaths;
	FlushPersistentDebugLines(GetWorld());
	if (!bShowPaths)
	{
		return;
	}

	for (const ATDPath* Path : TActorRange<ATDPath>(GetWorld()))
	{
		// Roads yellow, air routes cyan.
		const FColor LineColor = Path->GetTravelTag() == TDGameplayTags::Enemy_Air ? FColor::Cyan : FColor::Yellow;
		const float PathLength = Path->GetPathLength();
		FVector PreviousPoint = Path->GetLocationAtDistance(0.0f);
		for (float Distance = DebugPathSampleStep; Distance < PathLength + DebugPathSampleStep;
			 Distance += DebugPathSampleStep)
		{
			const FVector Point = Path->GetLocationAtDistance(FMath::Min(Distance, PathLength));
			DrawDebugLine(GetWorld(), PreviousPoint, Point, LineColor, true, -1.0f, 0, TDCheatManager::PathLineThickness);
			PreviousPoint = Point;
		}
		DrawDebugSphere(GetWorld(), Path->GetLocationAtDistance(0.0f), TDCheatManager::PathEndRadius,
			TDCheatManager::PathEndSegments, FColor::Green, true);
		DrawDebugSphere(GetWorld(), Path->GetLocationAtDistance(PathLength), TDCheatManager::PathEndRadius,
			TDCheatManager::PathEndSegments, FColor::Red, true);
	}
}

void UTDCheatManager::TDDamageAllEnemies(float Amount, const FString& DamageType)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}

	const FGameplayTag DamageTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Damage.") + DamageType), false);
	if (!DamageTag.IsValid())
	{
		UE_LOG(LogTD, Error, TEXT("TDDamageAllEnemies: unknown damage type '%s' (Physical, Magic, Fire)"), *DamageType);
		return;
	}

	FTDDamageInfo DamageInfo;
	DamageInfo.Amount = Amount;
	DamageInfo.DamageType = DamageTag;

	// Copy: killed enemies are removed from the list.
	const TArray<TObjectPtr<ATDEnemyBase>> Enemies = SpawnSubsystem->GetActiveEnemies();
	for (ATDEnemyBase* Enemy : Enemies)
	{
		if (IsValid(Enemy))
		{
			Enemy->GetHealthComponent()->ApplyDamage(DamageInfo);
		}
	}
}

void UTDCheatManager::TDApplyStatus(const FString& StatusName)
{
	const FTDStatusEffectSpec* Effect = DebugStatusEffects.FindByPredicate([&StatusName](const FTDStatusEffectSpec& Spec)
		{ return Spec.EffectTag.ToString().EndsWith(TEXT(".") + StatusName, ESearchCase::IgnoreCase); });
	if (!Effect)
	{
		UE_LOG(LogTD, Error, TEXT("TDApplyStatus: '%s' is not in DebugStatusEffects of %s"), *StatusName,
			*GetClass()->GetName());
		return;
	}

	const UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}
	for (ATDEnemyBase* Enemy : SpawnSubsystem->GetActiveEnemies())
	{
		if (IsValid(Enemy))
		{
			Enemy->GetStatusEffectComponent()->ApplyEffect(*Effect, nullptr);
		}
	}
}

void UTDCheatManager::TDShowEnemyHealth()
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.IsTimerActive(EnemyHealthTimerHandle))
	{
		TimerManager.ClearTimer(EnemyHealthTimerHandle);
		return;
	}

	TimerManager.SetTimer(EnemyHealthTimerHandle, this, &ThisClass::DrawEnemyHealth, DebugRefreshInterval, true,
		0.0f);
}

void UTDCheatManager::DrawEnemyHealth()
{
	const UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem)
	{
		return;
	}

	for (ATDEnemyBase* Enemy : SpawnSubsystem->GetActiveEnemies())
	{
		if (!IsValid(Enemy))
		{
			continue;
		}

		const UTDHealthComponent* Health = Enemy->GetHealthComponent();
		FString Text = FString::Printf(TEXT("%.0f/%.0f"), Health->GetHealth(), Health->GetMaxHealth());
		if (Health->GetMaxShield() > 0.0f)
		{
			Text += FString::Printf(TEXT(" shield %.0f"), Health->GetShield());
		}
		if (Enemy->GetEvasionChance() > 0.0f)
		{
			Text += FString::Printf(TEXT(" evade %.0f%%"), Enemy->GetEvasionChance() * 100.0f);
		}
		if (Enemy->GetTimeUntilNextRelease() >= 0.0f)
		{
			Text += FString::Printf(TEXT(" release in %.1fs"), Enemy->GetTimeUntilNextRelease());
		}
		FGameplayTagContainer Statuses;
		Enemy->GetStatusEffectComponent()->GetActiveEffectTags(Statuses);
		for (const FGameplayTag& Status : Statuses)
		{
			// Status.Burning -> Burning
			Text += TEXT(" ") + Status.GetTagName().ToString().RightChop(Status.RequestDirectParent().ToString().Len() + 1);
		}
		// Attached to the enemy, so the text follows it between refreshes.
		DrawDebugString(GetWorld(), FVector(0.0f, 0.0f, TDCheatManager::HealthTextHeight), Text, Enemy, FColor::White,
			DebugRefreshInterval);
	}
}

void UTDCheatManager::TDShowTowerRanges()
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.IsTimerActive(TowerRangesTimerHandle))
	{
		TimerManager.ClearTimer(TowerRangesTimerHandle);
		return;
	}

	TimerManager.SetTimer(TowerRangesTimerHandle, this, &ThisClass::DrawTowerRanges, DebugRefreshInterval, true, 0.0f);
}

void UTDCheatManager::DrawTowerRanges()
{
	const FVector Lift(0.0f, 0.0f, TDCheatManager::DebugLineHeight);
	for (ATDTowerBase* Tower : TActorRange<ATDTowerBase>(GetWorld()))
	{
		// Attack range cyan, support aura yellow; boosted towers show their bonus.
		const FVector Center = Tower->GetActorLocation() + Lift;
		const FColor CircleColor = Tower->GetAuraDamageBonus() > 0.0f ? FColor::Yellow : FColor::Cyan;
		DrawDebugCircle(GetWorld(), Center, Tower->GetAttackRange(), TDCheatManager::RangeCircleSegments, CircleColor, false,
			DebugRefreshInterval, 0, TDCheatManager::RangeCircleThickness, FVector::XAxisVector, FVector::YAxisVector,
			false);
		const float Bonus = Tower->GetReceivedDamageBonus();
		if (Bonus > 0.0f)
		{
			DrawDebugString(GetWorld(), FVector(0.0f, 0.0f, TDCheatManager::HealthTextHeight),
				FString::Printf(TEXT("+%.0f%%"), Bonus * 100.0f), Tower, FColor::Yellow,
				DebugRefreshInterval);
		}

		if (const ATDBeamTower* BeamTower = Cast<ATDBeamTower>(Tower); BeamTower && BeamTower->GetBeamMultiplier() > 1.0f)
		{
			DrawDebugString(GetWorld(), FVector(0.0f, 0.0f, TDCheatManager::HealthTextHeight),
				FString::Printf(TEXT("x%.1f"), BeamTower->GetBeamMultiplier()), Tower, FColor::Orange, DebugRefreshInterval);
		}

		if (const ATDRailgunTower* Railgun = Cast<ATDRailgunTower>(Tower); Railgun && Railgun->GetLastHitCount() > 0)
		{
			DrawDebugString(GetWorld(), FVector(0.0f, 0.0f, TDCheatManager::HealthTextHeight),
				FString::Printf(TEXT("hit %d"), Railgun->GetLastHitCount()), Tower, FColor::Orange, DebugRefreshInterval);
		}

		if (const ATDChainTower* Chain = Cast<ATDChainTower>(Tower); Chain && Chain->GetLastHitCount() > 0)
		{
			DrawDebugString(GetWorld(), FVector(0.0f, 0.0f, TDCheatManager::HealthTextHeight),
				FString::Printf(TEXT("chain %d"), Chain->GetLastHitCount()), Tower, FColor::Orange, DebugRefreshInterval);
		}

		if (const ATDFieldTower* Field = Cast<ATDFieldTower>(Tower); Field && Field->GetLastHitCount() > 0)
		{
			DrawDebugString(GetWorld(), FVector(0.0f, 0.0f, TDCheatManager::HealthTextHeight),
				FString::Printf(TEXT("field %d"), Field->GetLastHitCount()), Tower, FColor::Orange, DebugRefreshInterval);
		}

		if (const ATDEnemyBase* Target = Tower->GetCurrentTarget())
		{
			DrawDebugLine(GetWorld(), Center, Target->GetActorLocation() + Lift, FColor::Red, false,
				DebugRefreshInterval, 0, TDCheatManager::RangeCircleThickness);
		}
	}
}

void UTDCheatManager::TDShowGrid()
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.IsTimerActive(GridTimerHandle))
	{
		TimerManager.ClearTimer(GridTimerHandle);
		return;
	}

	TimerManager.SetTimer(GridTimerHandle, this, &ThisClass::DrawGrid, DebugRefreshInterval, true, 0.0f);
}

void UTDCheatManager::TDPlayEffect(const FString& EffectName, float Scale)
{
	const TObjectPtr<UNiagaraSystem>* Effect = DebugEffects.FindByPredicate([&EffectName](const UNiagaraSystem* System)
		{ return IsValid(System) && System->GetName().EndsWith(TEXT("_") + EffectName, ESearchCase::IgnoreCase); });
	if (!Effect)
	{
		UE_LOG(LogTD, Error, TEXT("TDPlayEffect: '%s' is not in DebugEffects of %s"), *EffectName,
			*GetClass()->GetName());
		return;
	}

	APlayerController* PlayerController = GetOuterAPlayerController();
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!PlayerController || !SpawnSubsystem)
	{
		return;
	}

	int32 ViewportWidth = 0;
	int32 ViewportHeight = 0;
	PlayerController->GetViewportSize(ViewportWidth, ViewportHeight);
	FHitResult Hit;
	if (!PlayerController->GetHitResultAtScreenPosition(FVector2D(ViewportWidth, ViewportHeight) * 0.5f,
			ECC_Visibility, false, Hit))
	{
		UE_LOG(LogTD, Warning, TEXT("TDPlayEffect: no ground in the middle of the screen"));
		return;
	}

	SpawnSubsystem->SpawnParticleEffect(*Effect, Hit.ImpactPoint + FVector(0.0f, 0.0f, TDCheatManager::EffectHeight),
		Scale);
}

void UTDCheatManager::TDPlaySound(const FString& SoundName)
{
	const TObjectPtr<USoundBase>* Sound = DebugSounds.FindByPredicate([&SoundName](const USoundBase* Candidate)
		{ return IsValid(Candidate) && Candidate->GetName().EndsWith(TEXT("_") + SoundName, ESearchCase::IgnoreCase); });
	if (!Sound)
	{
		UE_LOG(LogTD, Error, TEXT("TDPlaySound: '%s' is not in DebugSounds of %s"), *SoundName, *GetClass()->GetName());
		return;
	}

	if (const UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
	{
		AudioSubsystem->PlaySound(*Sound, false);
	}
}

void UTDCheatManager::TDResetTutorial()
{
	if (UTDTutorialSubsystem* Tutorial = GetWorld()->GetSubsystem<UTDTutorialSubsystem>())
	{
		Tutorial->Restart();
	}
}

void UTDCheatManager::TDSkipTutorial()
{
	if (UTDTutorialSubsystem* Tutorial = GetWorld()->GetSubsystem<UTDTutorialSubsystem>())
	{
		Tutorial->Skip();
	}
}

void UTDCheatManager::TDTutorialStep(int32 Step)
{
	if (UTDTutorialSubsystem* Tutorial = GetWorld()->GetSubsystem<UTDTutorialSubsystem>())
	{
		Tutorial->JumpToStep(Step - 1);
	}
}

void UTDCheatManager::TDEraLook(int32 EraIndex)
{
	const UTDProgressSubsystem* Progress = GetWorld()->GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	UTDEraLookSubsystem* Looks = GetWorld()->GetSubsystem<UTDEraLookSubsystem>();
	if (!Progress || !Looks || !Progress->GetEras().IsValidIndex(EraIndex))
	{
		UE_LOG(LogTD, Error, TEXT("TDEraLook: no era %d"), EraIndex);
		return;
	}

	Looks->ApplyLook(Progress->GetEras()[EraIndex]->Look);
	UE_LOG(LogTD, Log, TEXT("TDEraLook: look of %s (applied: %s)"), *Progress->GetEras()[EraIndex]->GetName(),
		Progress->GetEras()[EraIndex]->Look.bApply ? TEXT("yes") : TEXT("no, the era has no look"));
}

void UTDCheatManager::TDToggleMusic()
{
	if (UTDAudioSubsystem* AudioSubsystem = GetWorld()->GetSubsystem<UTDAudioSubsystem>())
	{
		AudioSubsystem->ToggleMusic();
	}
}

void UTDCheatManager::DrawGrid()
{
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	if (!Grid)
	{
		return;
	}

	const float HalfSide = Grid->GetCellSize() * 0.5f * TDCheatManager::GridCellDrawFraction;
	const FVector Extent(HalfSide, HalfSide, 0.0f);
	const FVector Lift(0.0f, 0.0f, TDCheatManager::DebugLineHeight);
	for (int32 Y = 0; Y < Grid->GetGridSize().Y; ++Y)
	{
		for (int32 X = 0; X < Grid->GetGridSize().X; ++X)
		{
			const FIntPoint Cell(X, Y);
			const FColor Color = Grid->IsBlocked(Cell) ? FColor::Red
				: Grid->GetOccupant(Cell)              ? FColor::Blue
				: Grid->IsWater(Cell)                  ? FColor::Cyan
													   : FColor::Green;
			DrawDebugBox(GetWorld(), Grid->GetCellCenter(Cell) + Lift, Extent, Color, false, DebugRefreshInterval);
		}
	}
}

void UTDCheatManager::SpawnNextEnemy()
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	if (!SpawnSubsystem || SpawnQueue.IsEmpty())
	{
		SpawnQueue.Reset();
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	UTDEnemyData* EnemyData = SpawnQueue[0];
	SpawnQueue.RemoveAt(0);
	ATDPath* Route = IsValid(EnemyData) ? ATDPath::FindRouteFor(GetWorld(), EnemyData->EnemyTags, NAME_None) : nullptr;
	if (!Route)
	{
		UE_LOG(LogTD, Error, TEXT("TDSpawnEnemies: no route in the level for %s (tags %s)"), *GetNameSafe(EnemyData),
			IsValid(EnemyData) ? *EnemyData->EnemyTags.ToStringSimple() : TEXT("none"));
		return;
	}

	SpawnSubsystem->SpawnEnemy(EnemyData, Route);
}

TArray<FString> UTDCheatManager::GetDebugEnemyNames() const
{
	TArray<FString> Names;
	for (const UTDEnemyData* EnemyData : DebugEnemies)
	{
		if (!IsValid(EnemyData))
		{
			continue;
		}

		// DA_Enemy_Harpy -> Harpy, the form FindDebugEnemy matches.
		FString Name = EnemyData->GetName();
		int32 SeparatorIndex = INDEX_NONE;
		if (Name.FindLastChar(TEXT('_'), SeparatorIndex))
		{
			Name.RightChopInline(SeparatorIndex + 1);
		}
		Names.Add(Name);
	}
	return Names;
}

UTDEnemyData* UTDCheatManager::FindDebugEnemy(const FString& EnemyName) const
{
	if (DebugEnemies.IsEmpty())
	{
		UE_LOG(LogTD, Error, TEXT("TDSpawnEnemies: DebugEnemies is empty in %s"), *GetClass()->GetName());
		return nullptr;
	}

	if (EnemyName.IsEmpty())
	{
		return DebugEnemies[0];
	}

	// Asset names look like DA_Enemy_Harpy; the command takes the last part.
	FString KnownNames;
	for (UTDEnemyData* EnemyData : DebugEnemies)
	{
		if (!IsValid(EnemyData))
		{
			continue;
		}
		if (EnemyData->GetName().EndsWith(TEXT("_") + EnemyName, ESearchCase::IgnoreCase))
		{
			return EnemyData;
		}
		KnownNames += TEXT(" ") + EnemyData->GetName();
	}

	UE_LOG(LogTD, Error, TEXT("TDSpawnEnemies: unknown enemy '%s'. Known:%s"), *EnemyName, *KnownNames);
	return nullptr;
}
