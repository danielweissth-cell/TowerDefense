#include "UI/TDMainMenuWidget.h"

#include "Components/Button.h"
#include "Core/TDMenuPlayerController.h"
#include "GameFramework/PlayerController.h"
#include "UI/TDHUD.h"

void UTDMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SettingsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSettingsClicked);
	PlayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlayClicked);
}

void UTDMainMenuWidget::HandlePlayClicked()
{
	if (ATDMenuPlayerController* PlayerController = GetOwningPlayer<ATDMenuPlayerController>())
	{
		PlayerController->StartGame();
	}
}

void UTDMainMenuWidget::HandleSettingsClicked()
{
	if (ATDHUD* TDHUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr)
	{
		TDHUD->ShowSettings();
	}
}
