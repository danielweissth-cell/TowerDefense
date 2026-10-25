#include "UI/TDMyLevelsEraButtonWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/TDEraData.h"

void UTDMyLevelsEraButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDMyLevelsEraButtonWidget::SetEra(UTDEraData* InEra)
{
	Era = InEra;
	Label->SetText(Era ? Era->DisplayName : FText::GetEmpty());
}

void UTDMyLevelsEraButtonWidget::HandleClicked()
{
	OnEraClicked.ExecuteIfBound(Era);
}
