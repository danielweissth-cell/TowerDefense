#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorModalWidget.generated.h"

class UTDLevelEditorSubsystem;

/** A window of the level editor over the board: taps and the mouse wheel on it never reach the board behind. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorModalWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UTDLevelEditorSubsystem* GetEditor() const;
};
