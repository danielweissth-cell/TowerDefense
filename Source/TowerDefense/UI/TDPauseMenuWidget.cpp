#include "UI/TDPauseMenuWidget.h"

#include "Components/Button.h"
#include "Core/TDPlayerController.h"

void UTDPauseMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ResumeButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleResumeClicked);
	RestartButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleRestartClicked);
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
