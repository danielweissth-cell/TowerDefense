#include "UI/TDDebugHUDWidget.h"

#include "Components/TextBlock.h"
#include "Core/TDGameState.h"
#include "Engine/World.h"

void UTDDebugHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ATDGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ATDGameState>() : nullptr;
	if (!ensureMsgf(GameState, TEXT("Debug HUD needs ATDGameState")))
	{
		return;
	}

	ObservedGameState = GameState;
	GameState->OnLivesChanged.AddDynamic(this, &ThisClass::HandleLivesChanged);
	HandleLivesChanged(GameState->GetLives());
}

void UTDDebugHUDWidget::NativeDestruct()
{
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnLivesChanged.RemoveDynamic(this, &ThisClass::HandleLivesChanged);
	}
	ObservedGameState.Reset();

	Super::NativeDestruct();
}

void UTDDebugHUDWidget::HandleLivesChanged(int32 Lives)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Lives"), FText::AsNumber(Lives));
	LivesText->SetText(FText::Format(LivesFormat, Arguments));
}
