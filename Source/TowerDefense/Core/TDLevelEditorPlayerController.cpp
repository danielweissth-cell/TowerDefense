#include "Core/TDLevelEditorPlayerController.h"

#include "Engine/World.h"
#include "Systems/TDLevelEditorSubsystem.h"

void ATDLevelEditorPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// The cells are always shown while editing.
	SetGridOverlayVisible(true);
}

void ATDLevelEditorPlayerController::HandleCellTapped(const FIntPoint& Cell, bool bIsCellValid)
{
	UTDLevelEditorSubsystem* Editor = GetWorld()->GetSubsystem<UTDLevelEditorSubsystem>();
	if (bIsCellValid && Editor && Editor->IsActive())
	{
		Editor->TapCell(Cell);
	}
}
