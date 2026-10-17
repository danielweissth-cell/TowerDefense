#include "Core/TDPlayerController.h"

#include "Blueprint/UserWidget.h"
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
#include "Systems/TDBuildGridSubsystem.h"
#include "Systems/TDSpawnSubsystem.h"
#include "TowerDefense.h"
#include "Towers/TDTowerBase.h"

ATDPlayerController::ATDPlayerController()
{
	CheatClass = UTDCheatManager::StaticClass();

	// The cursor is only visible on desktop (editor testing); phones have no cursor.
	bShowMouseCursor = true;
}

void ATDPlayerController::BeginPlay()
{
	Super::BeginPlay();

	CreateDebugHUD();

	if (ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>())
	{
		TDGameState->OnGoldChanged.AddDynamic(this, &ThisClass::HandleGoldChanged);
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
	if (!IsValid(TowerData))
	{
		return;
	}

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

void ATDPlayerController::CreateDebugHUD()
{
	if (!ensureMsgf(DebugHUDWidgetClass, TEXT("DebugHUDWidgetClass is not set in %s"), *GetClass()->GetName()))
	{
		return;
	}

	DebugHUDWidget = CreateWidget<UUserWidget>(this, DebugHUDWidgetClass);
	if (IsValid(DebugHUDWidget))
	{
		DebugHUDWidget->AddToViewport();
	}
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
	if (!Grid || !IsInBuildMode()
		|| !DeprojectScreenPositionToWorld(ScreenPosition.X, ScreenPosition.Y, RayOrigin, RayDirection)
		|| RayDirection.Z > -UE_KINDA_SMALL_NUMBER)
	{
		return;
	}

	const FVector GroundPoint =
		RayOrigin + RayDirection * ((Grid->GetGroundHeight() - RayOrigin.Z) / RayDirection.Z);
	FIntPoint Cell;
	if (Grid->WorldToCell(GroundPoint, Cell))
	{
		SetPreviewCell(Cell);
	}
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
	}
	else
	{
		PreviewTower = SpawnSubsystem->SpawnTower(BuildTowerData, FTransform(Location), true);
	}

	UpdatePreviewMaterial();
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
}

void ATDPlayerController::BroadcastBuildStateChanged()
{
	OnBuildStateChanged.Broadcast();
}
