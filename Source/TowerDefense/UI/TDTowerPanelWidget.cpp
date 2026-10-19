#include "UI/TDTowerPanelWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Data/TDTowerData.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Towers/TDTowerBase.h"

void UTDTowerPanelWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TargetingButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleTargetingClicked);
	UpgradeButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleUpgradeClicked);
	SellButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSellClicked);

	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnTowerSelectionChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
	}
	if (ATDGameState* GameState = GetWorld() ? GetWorld()->GetGameState<ATDGameState>() : nullptr)
	{
		ObservedGameState = GameState;
		GameState->OnMatchEnded.AddUniqueDynamic(this, &ThisClass::HandleMatchEnded);
	}
	Refresh();
}

void UTDTowerPanelWidget::NativeDestruct()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->OnTowerSelectionChanged.RemoveDynamic(this, &ThisClass::Refresh);
	}
	if (ATDGameState* GameState = ObservedGameState.Get())
	{
		GameState->OnMatchEnded.RemoveDynamic(this, &ThisClass::HandleMatchEnded);
	}
	ObservedGameState.Reset();

	Super::NativeDestruct();
}

void UTDTowerPanelWidget::Refresh()
{
	const ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>();
	const ATDTowerBase* Tower = PlayerController ? PlayerController->GetSelectedTower() : nullptr;
	const ATDGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ATDGameMode>() : nullptr;
	const ATDGameState* GameState = ObservedGameState.Get();
	const bool bVisible = IsValid(Tower) && GameMode && !(GameState && GameState->IsMatchOver());
	SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	if (!bVisible)
	{
		return;
	}

	FFormatNamedArguments TitleArguments;
	TitleArguments.Add(TEXT("Name"), Tower->GetTowerData()->DisplayName);
	TitleArguments.Add(TEXT("Level"), FText::AsNumber(Tower->GetLevelIndex() + 1));
	TitleText->SetText(FText::Format(TitleFormat, TitleArguments));
	TowerIcon->SetBrushFromTexture(Tower->GetTowerData()->Icon);

	// A support tower shows what it gives, any other tower what it gets.
	const bool bIsSupport = Tower->GetAuraDamageBonus() > 0.0f;
	const float Bonus = bIsSupport ? Tower->GetAuraDamageBonus() : Tower->GetReceivedDamageBonus();
	BonusText->SetVisibility(Bonus > 0.0f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	if (Bonus > 0.0f)
	{
		FFormatNamedArguments BonusArguments;
		BonusArguments.Add(TEXT("Bonus"), FText::AsPercent(Bonus));
		BonusText->SetText(FText::Format(bIsSupport ? AuraBonusFormat : ReceivedBonusFormat, BonusArguments));
	}

	TargetingButton->SetVisibility(Tower->CanShoot() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	FFormatNamedArguments TargetingArguments;
	TargetingArguments.Add(TEXT("Mode"), TargetingModeNames.FindRef(Tower->GetTargetingMode()));
	TargetingLabel->SetText(FText::Format(TargetingFormat, TargetingArguments));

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

void UTDTowerPanelWidget::HandleMatchEnded(ETDMatchResult Result)
{
	Refresh();
}

void UTDTowerPanelWidget::HandleTargetingClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->CycleSelectedTowerTargeting();
	}
}

void UTDTowerPanelWidget::HandleUpgradeClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->UpgradeSelectedTower();
	}
}

void UTDTowerPanelWidget::HandleSellClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->SellSelectedTower();
	}
}
