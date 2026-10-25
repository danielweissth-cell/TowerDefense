#include "Core/TDPlayerController.h"

#include "Components/MeshComponent.h"
#include "Core/TDCheatManager.h"
#include "Core/TDGameMode.h"
#include "Core/TDGameState.h"
#include "Data/TDTowerData.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/World.h"
#include "InputMappingContext.h"
#include "Level/TDGridOverlay.h"
#include "Level/TDRangeIndicator.h"
#include "Misc/CoreDelegates.h"
#include "Systems/TDBuildGridSubsystem.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "Systems/TDSettingsSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TowerDefense.h"
#include "Towers/TDTowerBase.h"
#include "UI/TDHUD.h"

ATDPlayerController::ATDPlayerController()
{
	CheatClass = UTDCheatManager::StaticClass();

	// The cursor is only visible on desktop (editor testing); phones have no cursor.
	bShowMouseCursor = true;
}

void ATDPlayerController::BeginPlay()
{
	Super::BeginPlay();

	ApplyFrameRateLimit(false);
	DeactivateHandle =
		FCoreDelegates::ApplicationWillDeactivateDelegate.AddUObject(this, &ThisClass::HandleApplicationWillDeactivate);

	if (ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>())
	{
		TDGameState->OnGoldChanged.AddDynamic(this, &ThisClass::HandleGoldChanged);
		TDGameState->OnMatchEnded.AddDynamic(this, &ThisClass::HandleMatchEnded);
	}

	if (!ensureMsgf(GameplayMappingContext, TEXT("GameplayMappingContext is not set in %s"), *GetClass()->GetName()))
	{
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (IsValid(InputSubsystem))
	{
		InputSubsystem->AddMappingContext(GameplayMappingContext, 0);
	}
	else
	{
		UE_LOG(LogTD, Error, TEXT("Enhanced Input subsystem not found, gameplay input is disabled"));
	}
}

void ATDPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	FCoreDelegates::ApplicationWillDeactivateDelegate.Remove(DeactivateHandle);
	Super::EndPlay(EndPlayReason);
}

void ATDPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent);
	if (!ensureMsgf(EnhancedInput, TEXT("Enhanced Input component is required")))
	{
		return;
	}

	if (ensureMsgf(PrimaryTouchAction, TEXT("PrimaryTouchAction is not set in %s"), *GetClass()->GetName()))
	{
		EnhancedInput->BindAction(PrimaryTouchAction, ETriggerEvent::Started, this, &ThisClass::OnPrimaryTouchStarted);
		EnhancedInput->BindAction(PrimaryTouchAction, ETriggerEvent::Completed, this, &ThisClass::OnPrimaryTouchEnded);
	}

	if (ensureMsgf(SecondaryTouchAction, TEXT("SecondaryTouchAction is not set in %s"), *GetClass()->GetName()))
	{
		EnhancedInput->BindAction(
			SecondaryTouchAction, ETriggerEvent::Started, this, &ThisClass::OnSecondaryTouchStarted);
	}
}

void ATDPlayerController::BeginBuildMode(UTDTowerData* TowerData)
{
	const ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
	if (!IsValid(TowerData) || (TDGameState && TDGameState->IsMatchOver()))
	{
		return;
	}

	ClearTowerSelection();
	ClearPreview();
	BuildTowerData = TowerData;
	SetGridOverlayVisible(true);
	BroadcastBuildStateChanged();
}

void ATDPlayerController::CancelBuildMode()
{
	ClearPreview();
	BuildTowerData = nullptr;
	SetGridOverlayVisible(false);
	BroadcastBuildStateChanged();
}

void ATDPlayerController::ConfirmBuild()
{
	ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	if (!GameMode || !HasBuildPreview() || !CanConfirmBuild())
	{
		return;
	}

	if (GameMode->BuildTower(BuildTowerData, PreviewCell))
	{
		CancelBuildMode();
	}
}

bool ATDPlayerController::HasBuildPreview() const
{
	return IsValid(PreviewTower);
}

bool ATDPlayerController::CanConfirmBuild() const
{
	const ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	return GameMode && IsInBuildMode() && GameMode->CanBuildTower(BuildTowerData, PreviewCell);
}

void ATDPlayerController::OnPrimaryTouchStarted()
{
	bIsTapCandidate = GetPrimaryTouchPosition(TouchStartPosition);
	TouchStartTime = GetWorld()->GetRealTimeSeconds();
}

void ATDPlayerController::OnPrimaryTouchEnded()
{
	if (!bIsTapCandidate)
	{
		return;
	}
	bIsTapCandidate = false;

	// On release the touch is no longer pressed; its last position is still reported.
	float LocationX = 0.0f;
	float LocationY = 0.0f;
	bool bIsPressed = false;
	GetInputTouchState(ETouchIndex::Touch1, LocationX, LocationY, bIsPressed);
	const FVector2D EndPosition(LocationX, LocationY);

	int32 ViewportWidth = 0;
	int32 ViewportHeight = 0;
	GetViewportSize(ViewportWidth, ViewportHeight);
	const float MaxMove = FMath::Min(ViewportWidth, ViewportHeight) * TapMaxMoveScreenFraction;
	const double Duration = GetWorld()->GetRealTimeSeconds() - TouchStartTime;
	if (FVector2D::Distance(TouchStartPosition, EndPosition) <= MaxMove && Duration <= TapMaxDuration)
	{
		HandleTap(EndPosition);
	}
}

void ATDPlayerController::OnSecondaryTouchStarted()
{
	bIsTapCandidate = false;
}

bool ATDPlayerController::GetPrimaryTouchPosition(FVector2D& OutScreenPosition) const
{
	float LocationX = 0.0f;
	float LocationY = 0.0f;
	bool bIsPressed = false;
	GetInputTouchState(ETouchIndex::Touch1, LocationX, LocationY, bIsPressed);
	OutScreenPosition = FVector2D(LocationX, LocationY);
	return bIsPressed;
}

void ATDPlayerController::HandleTap(const FVector2D& ScreenPosition)
{
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	FVector RayOrigin;
	FVector RayDirection;
	FIntPoint Cell = FIntPoint::NoneValue;
	if (Grid && DeprojectScreenPositionToWorld(ScreenPosition.X, ScreenPosition.Y, RayOrigin, RayDirection)
		&& RayDirection.Z < -UE_KINDA_SMALL_NUMBER)
	{
		const FVector GroundPoint =
			RayOrigin + RayDirection * ((Grid->GetGroundHeight() - RayOrigin.Z) / RayDirection.Z);
		Grid->WorldToCell(GroundPoint, Cell);
	}
	HandleCellTapped(Cell, Grid && Grid->IsValidCell(Cell));
}

void ATDPlayerController::HandleCellTapped(const FIntPoint& Cell, bool bIsCellValid)
{
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	if (IsInBuildMode())
	{
		if (bIsCellValid)
		{
			SetPreviewCell(Cell);
		}
		return;
	}

	// Outside build mode a tap selects the tower on the cell, or clears the selection.
	SelectTower(bIsCellValid ? Cast<ATDTowerBase>(Grid->GetOccupant(Cell)) : nullptr);
}

void ATDPlayerController::SetPreviewCell(const FIntPoint& Cell)
{
	UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	if (!SpawnSubsystem || !Grid)
	{
		return;
	}

	PreviewCell = Cell;
	const FVector Location = Grid->GetCellCenter(Cell);
	if (IsValid(PreviewTower))
	{
		PreviewTower->SetActorLocation(Location);
		PreviewTower->UpdateFoundation();
	}
	else
	{
		PreviewTower = SpawnSubsystem->SpawnTower(BuildTowerData, FTransform(Location), true);
	}

	UpdatePreviewMaterial();
	ShowRangeIndicator(PreviewTower);
	BroadcastBuildStateChanged();
}

void ATDPlayerController::ClearPreview()
{
	if (UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>())
	{
		SpawnSubsystem->DespawnTower(PreviewTower);
	}
	PreviewTower = nullptr;
	PreviewCell = FIntPoint::NoneValue;
	ShowRangeIndicator(nullptr);
}

void ATDPlayerController::UpdatePreviewMaterial()
{
	if (!IsValid(PreviewTower))
	{
		return;
	}

	UMaterialInterface* Material = CanConfirmBuild() ? PreviewValidMaterial : PreviewInvalidMaterial;
	TArray<UMeshComponent*> Meshes;
	PreviewTower->GetComponents<UMeshComponent>(Meshes);
	for (UMeshComponent* Mesh : Meshes)
	{
		for (int32 Index = 0; Index < Mesh->GetNumMaterials(); ++Index)
		{
			Mesh->SetMaterial(Index, Material);
		}
	}
}

void ATDPlayerController::SetGridOverlayVisible(bool bVisible)
{
	if (bVisible && !IsValid(GridOverlay))
	{
		UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
		if (!SpawnSubsystem || !ensureMsgf(GridOverlayClass, TEXT("GridOverlayClass is not set in %s"),
				*GetClass()->GetName()))
		{
			return;
		}
		GridOverlay = Cast<ATDGridOverlay>(SpawnSubsystem->SpawnEffect(GridOverlayClass, FTransform::Identity));
	}

	if (IsValid(GridOverlay))
	{
		GridOverlay->SetActorHiddenInGame(!bVisible);
	}
}

void ATDPlayerController::HandleGoldChanged(int32 Gold)
{
	if (HasBuildPreview())
	{
		UpdatePreviewMaterial();
		BroadcastBuildStateChanged();
	}

	if (IsValid(SelectedTower))
	{
		OnTowerSelectionChanged.Broadcast();
	}
}

void ATDPlayerController::CallNextWave()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->CallNextWave();
	}
}

void ATDPlayerController::CycleSelectedTowerTargeting()
{
	if (!IsValid(SelectedTower))
	{
		return;
	}

	const int32 ModeCount = StaticEnum<ETDTargetingMode>()->NumEnums() - 1; // without the generated _MAX
	const int32 NextMode = (static_cast<int32>(SelectedTower->GetTargetingMode()) + 1) % ModeCount;
	SelectedTower->SetTargetingMode(static_cast<ETDTargetingMode>(NextMode));
	OnTowerSelectionChanged.Broadcast();
}

void ATDPlayerController::PauseGame()
{
	const ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
	if (IsPaused() || (TDGameState && TDGameState->IsMatchOver()))
	{
		return;
	}

	CancelBuildMode();
	SetPause(true);
	ApplyFrameRateLimit(true);
	if (ATDHUD* TDHUD = GetHUD<ATDHUD>())
	{
		TDHUD->ShowPauseMenu();
	}
}

void ATDPlayerController::ResumeGame()
{
	if (ATDHUD* TDHUD = GetHUD<ATDHUD>())
	{
		TDHUD->HidePauseMenu();
	}
	SetPause(false);
	ApplyFrameRateLimit(false);
}

void ATDPlayerController::CycleGameSpeed()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->CycleGameSpeed();
	}
}

void ATDPlayerController::RestartMatch()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->RestartMatch();
	}
}

void ATDPlayerController::StartNextLevel()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->StartNextLevel();
	}
}

bool ATDPlayerController::CanReturnToLevelEditor() const
{
	const UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	return CustomLevels && CustomLevels->IsTestPlay();
}

void ATDPlayerController::ReturnToLevelEditor()
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->ReturnToEditor();
	}
}

void ATDPlayerController::ReturnToMainMenu()
{
	if (ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>())
	{
		GameMode->ReturnToMainMenu();
	}
}

void ATDPlayerController::HandleApplicationWillDeactivate()
{
	PauseGame();
}

void ATDPlayerController::ApplyFrameRateLimit(bool bInMenu) const
{
	const UGameInstance* GameInstance = GetGameInstance();
	if (const UTDSettingsSubsystem* Settings = GameInstance ? GameInstance->GetSubsystem<UTDSettingsSubsystem>() : nullptr)
	{
		Settings->ApplyFrameRateLimit(bInMenu);
	}
}

void ATDPlayerController::HandleMatchEnded(ETDMatchResult Result)
{
	ApplyFrameRateLimit(true);
	CancelBuildMode();
	ClearTowerSelection();
}

void ATDPlayerController::ClearTowerSelection()
{
	SelectTower(nullptr);
}

void ATDPlayerController::UpgradeSelectedTower()
{
	ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	if (GameMode && GameMode->UpgradeTower(SelectedTower))
	{
		ShowRangeIndicator(SelectedTower);
		OnTowerSelectionChanged.Broadcast();
	}
}

void ATDPlayerController::SellSelectedTower()
{
	ATDGameMode* GameMode = GetWorld()->GetAuthGameMode<ATDGameMode>();
	ATDTowerBase* Tower = SelectedTower;
	ClearTowerSelection();
	if (GameMode)
	{
		GameMode->SellTower(Tower);
	}
}

void ATDPlayerController::SelectTower(ATDTowerBase* Tower)
{
	if (Tower == SelectedTower)
	{
		return;
	}

	SelectedTower = Tower;
	ShowRangeIndicator(Tower);
	OnTowerSelectionChanged.Broadcast();
}

void ATDPlayerController::ShowRangeIndicator(const ATDTowerBase* Tower)
{
	if (!IsValid(Tower))
	{
		if (IsValid(RangeIndicator))
		{
			RangeIndicator->Hide();
		}
		return;
	}

	if (!IsValid(RangeIndicator))
	{
		UTDSpawnSubsystem* SpawnSubsystem = GetWorld()->GetSubsystem<UTDSpawnSubsystem>();
		if (!SpawnSubsystem || !ensureMsgf(RangeIndicatorClass, TEXT("RangeIndicatorClass is not set in %s"),
				*GetClass()->GetName()))
		{
			return;
		}
		RangeIndicator = Cast<ATDRangeIndicator>(SpawnSubsystem->SpawnEffect(RangeIndicatorClass, FTransform::Identity));
	}

	if (IsValid(RangeIndicator))
	{
		RangeIndicator->ShowAt(Tower->GetActorLocation(), Tower->GetAttackRange());
	}
}

void ATDPlayerController::BroadcastBuildStateChanged()
{
	OnBuildStateChanged.Broadcast();
}
