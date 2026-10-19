#include "UI/TDBuildButtonWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Core/TDPlayerController.h"
#include "Data/TDTowerData.h"
#include "Engine/Texture2D.h"

void UTDBuildButtonWidget::SetTower(UTDTowerData* InTowerData, int32 Cost)
{
	TowerData = InTowerData;
	if (!IsValid(TowerData))
	{
		return;
	}

	Icon->SetBrushFromTexture(TowerData->Icon);

	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Name"), TowerData->DisplayName);
	Arguments.Add(TEXT("Cost"), FText::AsNumber(Cost));
	Label->SetText(FText::Format(LabelFormat, Arguments));
}

void UTDBuildButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDBuildButtonWidget::HandleClicked()
{
	if (ATDPlayerController* PlayerController = GetOwningPlayer<ATDPlayerController>())
	{
		PlayerController->BeginBuildMode(TowerData);
	}
}
