#pragma once

#include "CoreMinimal.h"
#include "Core/TDPlayerController.h"
#include "TDLevelEditorPlayerController.generated.h"

/** Player controller of the level editor: the same camera and taps, but a tap edits the board instead of building. */
UCLASS()
class TOWERDEFENSE_API ATDLevelEditorPlayerController : public ATDPlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	virtual void HandleCellTapped(const FIntPoint& Cell, bool bIsCellValid) override;
};
