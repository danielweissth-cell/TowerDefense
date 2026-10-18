#include "UI/TDWaveControlWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Engine/World.h"

void UTDWaveControlWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NextWaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNextWaveClicked);

	ATDGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ATDGameState>() : nullptr;
	if (GameState)
	{
		ObservedGameState = GameState;
		GameState->OnWaveChanged.AddUniqueDynamic(this, &ThisClass::HandleWaveChanged);
		GameState->OnWaveCountdownChanged.AddUniqueDynamic(this, &ThisClass::HandleCountdownChanged);
		GameState->OnMatchEnded.AddUniqueDynamic(this, &ThisClass::HandleMatchEnded);
	}
	Refresh();
}

void UTDWaveControlWidget::NativeDestruct()
{
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnWaveChanged.RemoveDynamic(this, &ThisClass::HandleWaveChanged);
		GameState->OnWaveCountdownChanged.RemoveDynamic(this, &ThisClass::HandleCountdownChanged);
		GameState->OnMatchEnded.RemoveDynamic(this, &ThisClass::HandleMatchEnded);
	}
	ObservedGameState.Reset();

	Super::NativeDestruct();
}

void UTDWaveControlWidget::HandleWaveChanged(int32 CurrentWave, int32 TotalWaves)
{
	Refresh();
}

void UTDWaveControlWidget::HandleCountdownChanged(int32 SecondsLeft)
{
	Refresh();
}

void UTDWaveControlWidget::HandleMatchEnded(ETDMatchResult Result)
{
	Refresh();
}

void UTDWaveControlWidget::HandleNextWaveClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->CallNextWave();
	}
}

void UTDWaveControlWidget::Refresh()
{
	const ATDGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ATDGameMode>() : nullptr;
	const ATDGameState* GameState = ObservedGameState.Get();
	const bool bCanCall = GameMode && GameState && GameMode->CanCallNextWave();
	SetVisibility(bCanCall ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	if (!bCanCall)
	{
		return;
	}

	const int32 SecondsLeft = GameState->GetSecondsUntilNextWave();
	CountdownText->SetVisibility(SecondsLeft > 0 ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	if (SecondsLeft > 0)
	{
		FFormatNamedArguments CountdownArguments;
		CountdownArguments.Add(TEXT("Seconds"), FText::AsNumber(SecondsLeft));
		CountdownText->SetText(FText::Format(CountdownFormat, CountdownArguments));
	}

	const int32 Bonus = GameMode->GetEarlyWaveBonus();
	if (Bonus > 0)
	{
		FFormatNamedArguments BonusArguments;
		BonusArguments.Add(TEXT("Gold"), FText::AsNumber(Bonus));
		NextWaveLabel->SetText(FText::Format(NextWaveWithBonusFormat, BonusArguments));
	}
	else
	{
		NextWaveLabel->SetText(NextWaveText);
	}
}
