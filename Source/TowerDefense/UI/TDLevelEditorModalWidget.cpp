#include "UI/TDLevelEditorModalWidget.h"

#include "Engine/World.h"
#include "Systems/TDLevelEditorSubsystem.h"

FReply UTDLevelEditorModalWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

FReply UTDLevelEditorModalWidget::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	return FReply::Handled();
}

FReply UTDLevelEditorModalWidget::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return FReply::Handled();
}

UTDLevelEditorSubsystem* UTDLevelEditorModalWidget::GetEditor() const
{
	return GetWorld() ? GetWorld()->GetSubsystem<UTDLevelEditorSubsystem>() : nullptr;
}
