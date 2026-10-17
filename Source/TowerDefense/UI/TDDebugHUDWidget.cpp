#include "UI/TDDebugHUDWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Core/TDGameMode.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDLevelData.h"
#include "Data/TDTowerData.h"
#include "Towers/TDTowerBase.h"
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
	UpgradeButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleUpgradeClicked);
	SellButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSellClicked);
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnBuildStateChanged.AddUniqueDynamic(this, &ThisClass::HandleBuildStateChanged);
		PlayerController->OnTowerSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleTowerSelectionChanged);
	}
	HandleBuildStateChanged();
	HandleTowerSelectionChanged();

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
		PlayerController->OnTowerSelectionChanged.RemoveDynamic(this, &ThisClass::HandleTowerSelectionChanged);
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
	UpdatePanelVisibility();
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

void UTDDebugHUDWidget::HandleTowerSelectionChanged()
{
	UpdatePanelVisibility();

	const ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>();
	const ATDTowerBase* Tower = PlayerController ? PlayerController->GetSelectedTower() : nullptr;
	const ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	if (!IsValid(Tower) || !GameMode)
	{
		return;
	}

	FFormatNamedArguments TitleArguments;
	TitleArguments.Add(TEXT("Name"), Tower->GetTowerData()->DisplayName);
	TitleArguments.Add(TEXT("Level"), FText::AsNumber(Tower->GetLevelIndex() + 1));
	TowerTitleText->SetText(FText::Format(TowerTitleFormat, TitleArguments));

	if (Tower->HasNextLevel())
	{
		FFormatNamedArguments UpgradeArguments;
		UpgradeArguments.Add(TEXT("Cost"), FText::AsNumber(GameMode->GetUpgradeCost(Tower)));
		UpgradeLabel->SetText(FText::Format(UpgradeFormat, UpgradeArguments));
	}
	else
	{
		UpgradeLabel->SetText(MaxLevelText);
	}
	UpgradeButton->SetIsEnabled(GameMode->CanUpgradeTower(Tower));

	FFormatNamedArguments SellArguments;
	SellArguments.Add(TEXT("Gold"), FText::AsNumber(GameMode->GetSellValue(Tower)));
	SellLabel->SetText(FText::Format(SellFormat, SellArguments));
}

void UTDDebugHUDWidget::HandleUpgradeClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->UpgradeSelectedTower();
	}
}

void UTDDebugHUDWidget::HandleSellClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->SellSelectedTower();
	}
}

void UTDDebugHUDWidget::UpdatePanelVisibility()
{
	const ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>();
	const bool bInBuildMode = PlayerController && PlayerController->IsInBuildMode();
	const bool bHasSelection = PlayerController && IsValid(PlayerController->GetSelectedTower());

	const auto VisibleIf = [](bool bVisible)
	{
		return bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed;
	};
	BuildMenuPanel->SetVisibility(VisibleIf(!bInBuildMode && !bHasSelection));
	BuildConfirmPanel->SetVisibility(VisibleIf(bInBuildMode));
	TowerPanel->SetVisibility(VisibleIf(bHasSelection));
}
