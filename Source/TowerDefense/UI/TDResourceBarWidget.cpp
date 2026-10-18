#include "UI/TDResourceBarWidget.h"

#include "Components/TextBlock.h"
#include "Core/TDGameState.h"
#include "Engine/World.h"

void UTDResourceBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ATDGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ATDGameState>() : nullptr;
	if (!GameState)
	{
		return;
	}

	ObservedGameState = GameState;
	GameState->OnLivesChanged.AddUniqueDynamic(this, &ThisClass::HandleLivesChanged);
	GameState->OnGoldChanged.AddUniqueDynamic(this, &ThisClass::HandleGoldChanged);
	GameState->OnWaveChanged.AddUniqueDynamic(this, &ThisClass::HandleWaveChanged);
	HandleLivesChanged(GameState->GetLives());
	HandleGoldChanged(GameState->GetGold());
	HandleWaveChanged(GameState->GetCurrentWave(), GameState->GetTotalWaves());
}

void UTDResourceBarWidget::NativeDestruct()
{
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnLivesChanged.RemoveDynamic(this, &ThisClass::HandleLivesChanged);
		GameState->OnGoldChanged.RemoveDynamic(this, &ThisClass::HandleGoldChanged);
		GameState->OnWaveChanged.RemoveDynamic(this, &ThisClass::HandleWaveChanged);
	}
	ObservedGameState.Reset();

	Super::NativeDestruct();
}

void UTDResourceBarWidget::HandleLivesChanged(int32 Lives)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Lives"), FText::AsNumber(Lives));
	LivesText->SetText(FText::Format(LivesFormat, Arguments));
}

void UTDResourceBarWidget::HandleGoldChanged(int32 Gold)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Gold"), FText::AsNumber(Gold));
	GoldText->SetText(FText::Format(GoldFormat, Arguments));
}

void UTDResourceBarWidget::HandleWaveChanged(int32 CurrentWave, int32 TotalWaves)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Current"), FText::AsNumber(CurrentWave));
	Arguments.Add(TEXT("Total"), FText::AsNumber(TotalWaves));
	WaveText->SetText(FText::Format(WaveFormat, Arguments));
}
