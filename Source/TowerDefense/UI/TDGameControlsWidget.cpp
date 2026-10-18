#include "UI/TDGameControlsWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Engine/World.h"

void UTDGameControlsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PauseButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePauseClicked);
	SpeedButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSpeedClicked);

	if (ATDGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ATDGameState>() : nullptr)
	{
		ObservedGameState = GameState;
		GameState->OnGameSpeedChanged.AddUniqueDynamic(this, &ThisClass::HandleGameSpeedChanged);
		GameState->OnMatchEnded.AddUniqueDynamic(this, &ThisClass::HandleMatchEnded);
		HandleGameSpeedChanged(GameState->GetGameSpeed());
		HandleMatchEnded(GameState->GetMatchResult());
	}
}

void UTDGameControlsWidget::NativeDestruct()
{
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnGameSpeedChanged.RemoveDynamic(this, &ThisClass::HandleGameSpeedChanged);
		GameState->OnMatchEnded.RemoveDynamic(this, &ThisClass::HandleMatchEnded);
	}
	ObservedGameState.Reset();

	Super::NativeDestruct();
}

void UTDGameControlsWidget::HandleGameSpeedChanged(float GameSpeed)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Speed"), FText::AsNumber(GameSpeed));
	SpeedLabel->SetText(FText::Format(SpeedFormat, Arguments));
}

void UTDGameControlsWidget::HandleMatchEnded(ETDMatchResult Result)
{
	const ATDGameState* GameState = ObservedGameState.Get();
	SetVisibility(GameState && GameState->IsMatchOver() ? ESlateVisibility::Collapsed
														: ESlateVisibility::SelfHitTestInvisible);
}

void UTDGameControlsWidget::HandlePauseClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->PauseGame();
	}
}

void UTDGameControlsWidget::HandleSpeedClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->CycleGameSpeed();
	}
}
