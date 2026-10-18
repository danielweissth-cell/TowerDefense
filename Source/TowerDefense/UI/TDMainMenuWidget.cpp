#include "UI/TDMainMenuWidget.h"

#include "Components/Button.h"
#include "Core/TDMenuPlayerController.h"

void UTDMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PlayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlayClicked);
}

void UTDMainMenuWidget::HandlePlayClicked()
{
	if (ATDMenuPlayerController* PlayerController = GetOwningPlayer<ATDMenuPlayerController>())
	{
		PlayerController->StartGame();
	}
}
