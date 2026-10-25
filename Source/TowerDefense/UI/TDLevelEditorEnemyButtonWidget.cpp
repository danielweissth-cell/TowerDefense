#include "UI/TDLevelEditorEnemyButtonWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Data/TDEnemyData.h"
#include "Engine/Texture2D.h"

void UTDLevelEditorEnemyButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Button->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleClicked);
}

void UTDLevelEditorEnemyButtonWidget::SetEnemy(UTDEnemyData* InEnemy)
{
	Enemy = InEnemy;
	Icon->SetBrushFromTexture(Enemy ? Enemy->Icon.Get() : nullptr);
}

void UTDLevelEditorEnemyButtonWidget::SetSelected(bool bSelected)
{
	Button->SetIsEnabled(!bSelected);
}

void UTDLevelEditorEnemyButtonWidget::HandleClicked()
{
	OnEnemyClicked.ExecuteIfBound(Enemy);
}
