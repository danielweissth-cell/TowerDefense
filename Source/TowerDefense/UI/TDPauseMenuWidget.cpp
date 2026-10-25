#include "UI/TDPauseMenuWidget.h"

#include "Components/Button.h"
#include "Core/TDPlayerController.h"
#include "GameFramework/PlayerController.h"
#include "UI/TDHUD.h"

void UTDPauseMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SettingsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSettingsClicked);
	ResumeButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResumeClicked);
	RestartButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRestartClicked);
	MainMenuButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMainMenuClicked);
	BackToEditorButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackToEditorClicked);
	const ATDPlayerController* TDPlayerController = GetOwningPlayer<ATDPlayerController>();
	BackToEditorPanel->SetVisibility(TDPlayerController && TDPlayerController->CanReturnToLevelEditor()
		? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}

void UTDPauseMenuWidget::HandleResumeClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ResumeGame();
	}
}

void UTDPauseMenuWidget::HandleRestartClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->RestartMatch();
	}
}

void UTDPauseMenuWidget::HandleBackToEditorClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ReturnToLevelEditor();
	}
}

void UTDPauseMenuWidget::HandleMainMenuClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->ReturnToMainMenu();
	}
}

void UTDPauseMenuWidget::HandleSettingsClicked()
{
	if (ATDHUD* TDHUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr)
	{
		TDHUD->ShowSettings();
	}
}
