#include "UI/TDLevelEditorPropButtonWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "Systems/TDLevelEditorSubsystem.h"

void UTDLevelEditorPropButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDLevelEditorPropButtonWidget::SetProp(const FName& InPropId, UTexture2D* IconTexture)
{
	PropId = InPropId;
	Icon->SetBrushFromTexture(IconTexture);
}

void UTDLevelEditorPropButtonWidget::SetSelected(bool bSelected)
{
	Button->SetIsEnabled(!bSelected);
}

void UTDLevelEditorPropButtonWidget::HandleClicked()
{
	if (UTDLevelEditorSubsystem* Editor = GetWorld() ? GetWorld()->GetSubsystem<UTDLevelEditorSubsystem>() : nullptr)
	{
		Editor->SelectProp(PropId);
	}
}
