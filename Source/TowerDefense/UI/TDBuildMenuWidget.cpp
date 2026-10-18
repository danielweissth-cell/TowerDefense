#include "UI/TDBuildMenuWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWorldSettings.h"
#include "Data/TDLevelData.h"
#include "Engine/World.h"
#include "Towers/TDTowerBase.h"
#include "UI/TDBuildButtonWidget.h"

void UTDBuildMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ConfirmButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmClicked);
	CancelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCancelClicked);
	CreateTowerButtons();

	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnBuildStateChanged.AddUniqueDynamic(this, &ThisClass::HandleStateChanged);
		PlayerController->OnTowerSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleStateChanged);
	}
	if (ATDGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ATDGameState>() : nullptr)
	{
		ObservedGameState = GameState;
		GameState->OnMatchEnded.AddUniqueDynamic(this, &ThisClass::HandleMatchEnded);
	}
	HandleStateChanged();
}

void UTDBuildMenuWidget::NativeDestruct()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnBuildStateChanged.RemoveDynamic(this, &ThisClass::HandleStateChanged);
		PlayerController->OnTowerSelectionChanged.RemoveDynamic(this, &ThisClass::HandleStateChanged);
	}
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnMatchEnded.RemoveDynamic(this, &ThisClass::HandleMatchEnded);
	}
	ObservedGameState.Reset();

	Super::NativeDestruct();
}

void UTDBuildMenuWidget::CreateTowerButtons()
{
	TowerList->ClearChildren();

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
			TowerList->AddChild(BuildButton);
		}
	}
}

void UTDBuildMenuWidget::HandleStateChanged()
{
	const ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>();
	const ATDGameState* GameState = ObservedGameState.Get();
	const bool bIsMatchOver = GameState && GameState->IsMatchOver();
	const bool bHasSelection = PlayerController && IsValid(PlayerController->GetSelectedTower());
	const bool bInBuildMode = PlayerController && PlayerController->IsInBuildMode();

	SetVisibility(!bIsMatchOver && !bHasSelection ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	TowerList->SetVisibility(bInBuildMode ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
	ConfirmPanel->SetVisibility(bInBuildMode ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);

	// Hidden, not collapsed: the cancel button keeps its place while no cell is chosen yet.
	const bool bHasPreview = PlayerController && PlayerController->HasBuildPreview();
	ConfirmButton->SetVisibility(bHasPreview ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	ConfirmButton->SetIsEnabled(PlayerController && PlayerController->CanConfirmBuild());
}

void UTDBuildMenuWidget::HandleMatchEnded(ETDMatchResult Result)
{
	HandleStateChanged();
}

void UTDBuildMenuWidget::HandleConfirmClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ConfirmBuild();
	}
}

void UTDBuildMenuWidget::HandleCancelClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->CancelBuildMode();
	}
}
