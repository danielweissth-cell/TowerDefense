#include "UI/TDDebugHUDWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Core/TDGameMode.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDLevelData.h"
#include "UI/TDBuildButtonWidget.h"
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

	CreateBuildButtons();
	ConfirmBuildButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmBuildClicked);
	CancelBuildButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelBuildClicked);
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnBuildStateChanged.AddUniqueDynamic(this, &ThisClass::HandleBuildStateChanged);
	}
	HandleBuildStateChanged();

	ObservedGameState = GameState;
	GameState->OnLivesChanged.AddDynamic(this, &ThisClass::HandleLivesChanged);
	GameState->OnGoldChanged.AddDynamic(this, &ThisClass::HandleGoldChanged);
	HandleLivesChanged(GameState->GetLives());
	HandleGoldChanged(GameState->GetGold());
}

void UTDDebugHUDWidget::NativeDestruct()
{
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnLivesChanged.RemoveDynamic(this, &ThisClass::HandleLivesChanged);
		GameState->OnGoldChanged.RemoveDynamic(this, &ThisClass::HandleGoldChanged);
	}
	ObservedGameState.Reset();

	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnBuildStateChanged.RemoveDynamic(this, &ThisClass::HandleBuildStateChanged);
	}

	Super::NativeDestruct();
}

void UTDDebugHUDWidget::HandleLivesChanged(int32 Lives)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Lives"), FText::AsNumber(Lives));
	LivesText->SetText(FText::Format(LivesFormat, Arguments));
}

void UTDDebugHUDWidget::HandleGoldChanged(int32 Gold)
{
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Gold"), FText::AsNumber(Gold));
	GoldText->SetText(FText::Format(GoldFormat, Arguments));
}

void UTDDebugHUDWidget::CreateBuildButtons()
{
	BuildMenuPanel->ClearChildren();

	const ATDWorldSettings* WorldSettings = Cast<ATDWorldSettings>(GetWorld()->GetWorldSettings());
	const UTDLevelData* LevelData = WorldSettings ? WorldSettings->GetLevelData() : nullptr;
	const ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	if (!IsValid(LevelData) || !GameMode || !ensureMsgf(BuildButtonClass, TEXT("BuildButtonClass is not set")))
	{
		return;
	}

	for (UTDTowerData* TowerData : LevelData->AvailableTowers)
	{
		UTDBuildButtonWidget* BuildButton = CreateWidget<UTDBuildButtonWidget>(this, BuildButtonClass);
		if (IsValid(BuildButton))
		{
			BuildButton->SetTower(TowerData, GameMode->GetBuildCost(TowerData));
			BuildMenuPanel->AddChild(BuildButton);
		}
	}
}

void UTDDebugHUDWidget::HandleBuildStateChanged()
{
	const ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>();
	const bool bInBuildMode = PlayerController && PlayerController->IsInBuildMode();

	BuildMenuPanel->SetVisibility(bInBuildMode ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
	BuildConfirmPanel->SetVisibility(bInBuildMode ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	ConfirmBuildButton->SetVisibility(
		PlayerController && PlayerController->HasBuildPreview() ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	ConfirmBuildButton->SetIsEnabled(PlayerController && PlayerController->CanConfirmBuild());
}

void UTDDebugHUDWidget::HandleConfirmBuildClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ConfirmBuild();
	}
}

void UTDDebugHUDWidget::HandleCancelBuildClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->CancelBuildMode();
	}
}
