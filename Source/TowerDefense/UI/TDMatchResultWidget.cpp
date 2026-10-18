#include "UI/TDMatchResultWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"

void UTDMatchResultWidget::SetResult(ETDMatchResult Result)
{
	ResultText->SetText(Result == ETDMatchResult::Victory ? VictoryText : DefeatText);
}

void UTDMatchResultWidget::NativeConstruct()
{
	Super::NativeConstruct();

	RestartButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRestartClicked);
	MainMenuButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMainMenuClicked);
}

void UTDMatchResultWidget::HandleRestartClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->RestartMatch();
	}
}

void UTDMatchResultWidget::HandleMainMenuClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ReturnToMainMenu();
	}
}
