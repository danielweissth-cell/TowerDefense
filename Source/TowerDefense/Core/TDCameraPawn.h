#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "TDCameraPawn.generated.h"

class UCameraComponent;
class UInputAction;
class USpringArmComponent;
struct FInputActionValue;

/**
 * Tilted top-down camera. One finger drags the map, two fingers pinch to zoom.
 * In the editor the mouse emulates a finger (Use Mouse for Touch) and the wheel zooms.
 * The pawn's root stays on the ground; the spring arm length is the zoom distance.
 */
UCLASS()
class TOWERDEFENSE_API ATDCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	ATDCameraPawn();

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

protected:
	virtual void BeginPlay() override;

private:
	void OnPrimaryTouchStarted();
	void OnPrimaryTouchMoved();
	void OnPrimaryTouchEnded();

	void OnPinchStarted();
	void OnPinchMoved();
	void OnPinchEnded();

	void OnWheelZoom(const FInputActionValue& Value);

	/** Starts dragging from the current position of the first finger. */
	void BeginPan();

	void SetZoomDistance(float NewDistance);

	/**
	 * Keeps the depth of field focused on the ground in the middle of the screen (tilt-shift look, DECISIONS #84).
	 * The blur itself is set in the camera's post process settings in the Blueprint.
	 */
	void UpdateFocusDistance();

	/** Puts the pawn's root on the ground below it, so panning works on the ground plane. */
	void SnapToGround();

	/** Limits camera movement to the area around all paths and the build grid (DECISIONS #47). */
	void CalculateMovementBounds();

	/** The whole grid was rebuilt (Cell = NoneValue): the board may have another size (level editor). */
	void HandleGridCellChanged(FIntPoint Cell);

	void ClampToMovementBounds();

	/** Intersects the view ray through a screen point with the horizontal plane at the pawn's height. */
	bool GetGroundPointUnderScreenPosition(const FVector2D& ScreenPosition, FVector& OutGroundPoint) const;

	bool GetTouchPosition(ETouchIndex::Type TouchIndex, FVector2D& OutScreenPosition) const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Camera")
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "TD|Camera")
	TObjectPtr<UCameraComponent> Camera;

	/** Camera tilt in degrees. Negative looks down. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Camera", meta = (ClampMin = "-89", ClampMax = "-10"))
	float CameraPitch = -55.0f;

	/** Distance from the ground point to the camera at level start. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Camera", meta = (ClampMin = "0"))
	float DefaultZoomDistance = 2500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Camera", meta = (ClampMin = "0"))
	float MinZoomDistance = 1000.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Camera", meta = (ClampMin = "0"))
	float MaxZoomDistance = 5000.0f;

	/** Fraction of the current distance changed by one mouse wheel notch. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Camera", meta = (ClampMin = "0.01", ClampMax = "0.5"))
	float WheelZoomStep = 0.1f;

	/** How far the camera focus may go beyond the paths, cm. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Camera", meta = (ClampMin = "0"))
	float MovementBoundsMargin = 500.0f;

	/** First finger (or left mouse button in the editor). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Input")
	TObjectPtr<UInputAction> PrimaryTouchAction;

	/** Second finger, enables pinch zoom. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Input")
	TObjectPtr<UInputAction> SecondaryTouchAction;

	/** Mouse wheel zoom (editor and desktop only). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Input")
	TObjectPtr<UInputAction> WheelZoomAction;

private:
	/** Allowed area for the camera focus; invalid when the level has no paths and no grid. */
	FBox MovementBounds = FBox(ForceInit);

	/** Ground point that stays under the finger while dragging. */
	FVector PanGrabPoint = FVector::ZeroVector;

	float PinchStartScreenDistance = 0.0f;
	float PinchStartZoomDistance = 0.0f;

	bool bIsPanning = false;
	bool bIsPinching = false;
};
