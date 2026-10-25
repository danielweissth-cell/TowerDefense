#include "Core/TDCameraPawn.h"

#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Level/TDPath.h"
#include "Systems/TDBuildGridSubsystem.h"
#include "TowerDefense.h"

namespace TDCameraPawn
{
	/** How far down to look for the ground when the level starts. */
	constexpr float GroundTraceLength = 100000.0f;
}

ATDCameraPawn::ATDCameraPawn()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = false;
	SpringArm->bUsePawnControlRotation = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
}

void ATDCameraPawn::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Applied here so the Blueprint viewport shows the configured view.
	SpringArm->SetRelativeRotation(FRotator(CameraPitch, 0.0f, 0.0f));
	SpringArm->TargetArmLength = FMath::Clamp(DefaultZoomDistance, MinZoomDistance, MaxZoomDistance);
}

void ATDCameraPawn::BeginPlay()
{
	Super::BeginPlay();

	ensureMsgf(MinZoomDistance <= MaxZoomDistance, TEXT("MinZoomDistance is greater than MaxZoomDistance in %s"),
		*GetClass()->GetName());
	SnapToGround();
	CalculateMovementBounds();
	UpdateFocusDistance();
	if (UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>())
	{
		Grid->OnCellChanged.AddUObject(this, &ThisClass::HandleGridCellChanged);
	}
}

void ATDCameraPawn::HandleGridCellChanged(FIntPoint Cell)
{
	if (Cell == FIntPoint::NoneValue)
	{
		CalculateMovementBounds();
	}
}

void ATDCameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!ensureMsgf(EnhancedInput, TEXT("Enhanced Input component is required")))
	{
		return;
	}

	if (ensureMsgf(PrimaryTouchAction, TEXT("PrimaryTouchAction is not set in %s"), *GetClass()->GetName()))
	{
		EnhancedInput->BindAction(PrimaryTouchAction, ETriggerEvent::Started, this, &ThisClass::OnPrimaryTouchStarted);
		EnhancedInput->BindAction(PrimaryTouchAction, ETriggerEvent::Triggered, this, &ThisClass::OnPrimaryTouchMoved);
		EnhancedInput->BindAction(PrimaryTouchAction, ETriggerEvent::Completed, this, &ThisClass::OnPrimaryTouchEnded);
	}

	if (ensureMsgf(SecondaryTouchAction, TEXT("SecondaryTouchAction is not set in %s"), *GetClass()->GetName()))
	{
		EnhancedInput->BindAction(SecondaryTouchAction, ETriggerEvent::Started, this, &ThisClass::OnPinchStarted);
		EnhancedInput->BindAction(SecondaryTouchAction, ETriggerEvent::Triggered, this, &ThisClass::OnPinchMoved);
		EnhancedInput->BindAction(SecondaryTouchAction, ETriggerEvent::Completed, this, &ThisClass::OnPinchEnded);
	}

	if (ensureMsgf(WheelZoomAction, TEXT("WheelZoomAction is not set in %s"), *GetClass()->GetName()))
	{
		EnhancedInput->BindAction(WheelZoomAction, ETriggerEvent::Triggered, this, &ThisClass::OnWheelZoom);
	}
}

void ATDCameraPawn::OnPrimaryTouchStarted()
{
	if (!bIsPinching)
	{
		BeginPan();
	}
}

void ATDCameraPawn::OnPrimaryTouchMoved()
{
	if (!bIsPanning || bIsPinching)
	{
		return;
	}

	FVector2D ScreenPosition;
	FVector GroundPoint;
	if (!GetTouchPosition(ETouchIndex::Touch1, ScreenPosition)
		|| !GetGroundPointUnderScreenPosition(ScreenPosition, GroundPoint))
	{
		return;
	}

	// Move the camera so the grabbed ground point returns under the finger.
	FVector Offset = PanGrabPoint - GroundPoint;
	Offset.Z = 0.0f;
	AddActorWorldOffset(Offset);
	ClampToMovementBounds();
}

void ATDCameraPawn::OnPrimaryTouchEnded()
{
	bIsPanning = false;
}

void ATDCameraPawn::OnPinchStarted()
{
	FVector2D FirstPosition;
	FVector2D SecondPosition;
	if (!GetTouchPosition(ETouchIndex::Touch1, FirstPosition) || !GetTouchPosition(ETouchIndex::Touch2, SecondPosition))
	{
		return;
	}

	bIsPinching = true;
	bIsPanning = false;
	PinchStartScreenDistance = FVector2D::Distance(FirstPosition, SecondPosition);
	PinchStartZoomDistance = SpringArm->TargetArmLength;
}

void ATDCameraPawn::OnPinchMoved()
{
	FVector2D FirstPosition;
	FVector2D SecondPosition;
	if (!bIsPinching || PinchStartScreenDistance <= UE_KINDA_SMALL_NUMBER
		|| !GetTouchPosition(ETouchIndex::Touch1, FirstPosition) || !GetTouchPosition(ETouchIndex::Touch2, SecondPosition))
	{
		return;
	}

	const float ScreenDistance = FVector2D::Distance(FirstPosition, SecondPosition);
	if (ScreenDistance > UE_KINDA_SMALL_NUMBER)
	{
		// Fingers apart -> closer camera.
		SetZoomDistance(PinchStartZoomDistance * PinchStartScreenDistance / ScreenDistance);
	}
}

void ATDCameraPawn::OnPinchEnded()
{
	bIsPinching = false;

	// The first finger may still be on the screen: continue dragging from its current position.
	FVector2D ScreenPosition;
	if (GetTouchPosition(ETouchIndex::Touch1, ScreenPosition))
	{
		BeginPan();
	}
}

void ATDCameraPawn::OnWheelZoom(const FInputActionValue& Value)
{
	const float WheelDelta = Value.Get<float>();
	SetZoomDistance(SpringArm->TargetArmLength * (1.0f - WheelDelta * WheelZoomStep));
}

void ATDCameraPawn::BeginPan()
{
	FVector2D ScreenPosition;
	bIsPanning = GetTouchPosition(ETouchIndex::Touch1, ScreenPosition)
		&& GetGroundPointUnderScreenPosition(ScreenPosition, PanGrabPoint);
}

void ATDCameraPawn::SetZoomDistance(float NewDistance)
{
	SpringArm->TargetArmLength = FMath::Clamp(NewDistance, MinZoomDistance, MaxZoomDistance);
	UpdateFocusDistance();
}

void ATDCameraPawn::UpdateFocusDistance()
{
	// The arm ends at the pawn, which stands on the ground under the middle of the screen.
	Camera->PostProcessSettings.bOverride_DepthOfFieldFocalDistance = true;
	Camera->PostProcessSettings.DepthOfFieldFocalDistance = SpringArm->TargetArmLength;
}

void ATDCameraPawn::SnapToGround()
{
	const FVector Start = GetActorLocation();
	const FVector End = Start - FVector::UpVector * TDCameraPawn::GroundTraceLength;

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(TDCameraGroundTrace), false, this);
	FHitResult Hit;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic, QueryParams))
	{
		SetActorLocation(Hit.ImpactPoint);
	}
	else
	{
		UE_LOG(LogTD, Warning, TEXT("Camera found no ground below %s, panning uses its spawn height"),
			*Start.ToString());
	}
}

void ATDCameraPawn::CalculateMovementBounds()
{
	MovementBounds = FBox(ForceInit);
	for (const ATDPath* Path : TActorRange<ATDPath>(GetWorld()))
	{
		MovementBounds += Path->GetComponentsBoundingBox(true);
	}
	const UTDBuildGridSubsystem* Grid = GetWorld()->GetSubsystem<UTDBuildGridSubsystem>();
	if (Grid && Grid->GetGridSize().X > 0 && Grid->GetGridSize().Y > 0)
	{
		const FIntPoint LastCell = Grid->GetGridSize() - FIntPoint(1, 1);
		MovementBounds += Grid->GetCellCenter(FIntPoint::ZeroValue);
		MovementBounds += Grid->GetCellCenter(LastCell);
	}

	if (MovementBounds.IsValid)
	{
		MovementBounds = MovementBounds.ExpandBy(FVector(MovementBoundsMargin, MovementBoundsMargin, 0.0f));
		ClampToMovementBounds();
	}
	else
	{
		UE_LOG(LogTD, Warning, TEXT("Camera found no ATDPath and no build grid in the level, movement is not limited"));
	}
}

void ATDCameraPawn::ClampToMovementBounds()
{
	if (!MovementBounds.IsValid)
	{
		return;
	}

	FVector Location = GetActorLocation();
	Location.X = FMath::Clamp(Location.X, MovementBounds.Min.X, MovementBounds.Max.X);
	Location.Y = FMath::Clamp(Location.Y, MovementBounds.Min.Y, MovementBounds.Max.Y);
	SetActorLocation(Location);
}

bool ATDCameraPawn::GetGroundPointUnderScreenPosition(const FVector2D& ScreenPosition, FVector& OutGroundPoint) const
{
	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!IsValid(PlayerController))
	{
		return false;
	}

	FVector RayOrigin;
	FVector RayDirection;
	if (!PlayerController->DeprojectScreenPositionToWorld(ScreenPosition.X, ScreenPosition.Y, RayOrigin, RayDirection))
	{
		return false;
	}

	// A ray pointing up or along the horizon never reaches the ground.
	if (RayDirection.Z > -UE_KINDA_SMALL_NUMBER)
	{
		return false;
	}

	const double GroundHeight = GetActorLocation().Z;
	const double RayLength = (GroundHeight - RayOrigin.Z) / RayDirection.Z;
	OutGroundPoint = RayOrigin + RayDirection * RayLength;
	return true;
}

bool ATDCameraPawn::GetTouchPosition(ETouchIndex::Type TouchIndex, FVector2D& OutScreenPosition) const
{
	const APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (!IsValid(PlayerController))
	{
		return false;
	}

	double LocationX = 0.0;
	double LocationY = 0.0;
	bool bIsPressed = false;
	PlayerController->GetInputTouchState(TouchIndex, LocationX, LocationY, bIsPressed);
	OutScreenPosition = FVector2D(LocationX, LocationY);
	return bIsPressed;
}
