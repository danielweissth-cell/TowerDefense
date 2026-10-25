#include "UI/TDLevelEditorEnemyChipWidget.h"

#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Data/TDEnemyData.h"
#include "Engine/Texture2D.h"

void UTDLevelEditorEnemyChipWidget::SetGroup(const UTDEnemyData* Enemy, int32 Count)
{
	Icon->SetBrushFromTexture(Enemy ? Enemy->Icon.Get() : nullptr);
	FFormatNamedArguments Arguments;
	Arguments.Add(TEXT("Count"), FText::AsNumber(Count));
	CountText->SetText(FText::Format(CountFormat, Arguments));
}
