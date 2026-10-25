#include "UI/TDMatchResultWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Engine/World.h"
#include "UI/TDStarsWidget.h"

void UTDMatchResultWidget::SetResult(ETDMatchResult Result, int32 InStars)
{
	const bool bVictory = Result == ETDMatchResult::Victory;
	ResultText->SetText(bVictory ? VictoryText : DefeatText);
	Stars->SetStars(InStars);
	Stars->SetVisibility(bVictory ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);

	const ATDGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ATDGameMode>() : nullptr;
	const bool bHasNext = bVictory && GameMode && GameMode->GetUnlockedNextLevel();
	NextLevelButton->SetVisibility(bHasNext ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void UTDMatchResultWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RestartButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRestartClicked);
	NextLevelButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNextLevelClicked);
	MainMenuButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMainMenuClicked);
	BackToEditorButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackToEditorClicked);
	const ATDPlayerController* TDPlayerController = GetOwningPlayer<ATDPlayerController>();
	BackToEditorPanel->SetVisibility(TDPlayerController && TDPlayerController->CanReturnToLevelEditor()
		? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}

void UTDMatchResultWidget::HandleNextLevelClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->StartNextLevel();
	}
}

void UTDMatchResultWidget::HandleRestartClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->RestartMatch();
	}
}

void UTDMatchResultWidget::HandleBackToEditorClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ReturnToLevelEditor();
	}
}

void UTDMatchResultWidget::HandleMainMenuClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ReturnToMainMenu();
	}
}
