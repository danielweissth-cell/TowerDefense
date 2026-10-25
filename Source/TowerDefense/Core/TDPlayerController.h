#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDPlayerController.generated.h"

class ATDGridOverlay;
class ATDRangeIndicator;
class ATDTowerBase;
class UInputAction;
class UInputMappingContext;
class UMaterialInterface;
class UTDTowerData;
enum class ETDMatchResult : uint8;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTDOnBuildStateChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FTDOnTowerSelectionChanged);

/**
 * Player input entry point. Recognizes taps (the camera pawn handles drag and pinch),
 * runs build mode (choose tower -> tap a cell -> preview -> confirm) and tower selection (tap a tower -> upgrade / sell).
 * UI calls the public commands and listens to OnBuildStateChanged; the rules live in ATDGameMode.
 */
UCLASS()
class TOWERDEFENSE_API ATDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDPlayerController();

	/** Enters build mode for a tower type and shows the grid highlight. */
	UFUNCTION(BlueprintCallable, Category = "TD|Build")
	void BeginBuildMode(UTDTowerData* TowerData);

	UFUNCTION(BlueprintCallable, Category = "TD|Build")
	void CancelBuildMode();

	/** Builds the previewed tower. Leaves build mode on success. */
	UFUNCTION(BlueprintCallable, Category = "TD|Build")
	void ConfirmBuild();

	UFUNCTION(BlueprintPure, Category = "TD|Build")
	bool IsInBuildMode() const { return BuildTowerData != nullptr; }

	/** True when a cell is chosen in build mode (the confirm button should be visible). */
	UFUNCTION(BlueprintPure, Category = "TD|Build")
	bool HasBuildPreview() const;

	/** True when the previewed tower can be built: free cell and enough gold. */
	UFUNCTION(BlueprintPure, Category = "TD|Build")
	bool CanConfirmBuild() const;

	/** Broadcast when build mode, the chosen cell or affordability changes. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Build")
	FTDOnBuildStateChanged OnBuildStateChanged;

	UFUNCTION(BlueprintPure, Category = "TD|Tower")
	ATDTowerBase* GetSelectedTower() const { return SelectedTower; }

	UFUNCTION(BlueprintCallable, Category = "TD|Tower")
	void ClearTowerSelection();

	UFUNCTION(BlueprintCallable, Category = "TD|Tower")
	void UpgradeSelectedTower();

	/** Switches the selected tower to the next targeting mode (First -> Last -> Strongest -> Closest -> First). */
	UFUNCTION(BlueprintCallable, Category = "TD|Tower")
	void CycleSelectedTowerTargeting();

	/** Sells the selected tower and clears the selection. */
	UFUNCTION(BlueprintCallable, Category = "TD|Tower")
	void SellSelectedTower();

	/** Starts the next wave now; pays the early call bonus during the countdown. */
	UFUNCTION(BlueprintCallable, Category = "TD|Wave")
	void CallNextWave();

	/** Pauses the game and opens the pause menu. Does nothing after the match ends. */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void PauseGame();

	/** Closes the pause menu and continues. */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void ResumeGame();

	/** Switches the game speed (x1 -> x2 -> x3). */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void CycleGameSpeed();

	/** Reloads the level (end screen button). */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void RestartMatch();

	/** Opens the next level (victory screen button). */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void StartNextLevel();

	/** True while a level started by the level editor's Test button is played. */
	UFUNCTION(BlueprintPure, Category = "TD|Match")
	bool CanReturnToLevelEditor() const;

	/** Opens the level editor again on the level being test played (pause and end screen button). */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void ReturnToLevelEditor();

	/** Leaves the level for the main menu (pause and end screen button). */
	UFUNCTION(BlueprintCallable, Category = "TD|Match")
	void ReturnToMainMenu();

	/** Broadcast when a tower is selected or deselected, upgraded, or affordability changes. */
	UPROPERTY(BlueprintAssignable, Category = "TD|Tower")
	FTDOnTowerSelectionChanged OnTowerSelectionChanged;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void SetupInputComponent() override;

	/** A tap landed on a build grid cell (bIsCellValid) or outside the grid. Builds or selects towers here. */
	virtual void HandleCellTapped(const FIntPoint& Cell, bool bIsCellValid);

	void SetGridOverlayVisible(bool bVisible);

private:
	void OnPrimaryTouchStarted();
	void OnPrimaryTouchEnded();
	void OnSecondaryTouchStarted();

	bool GetPrimaryTouchPosition(FVector2D& OutScreenPosition) const;

	void HandleTap(const FVector2D& ScreenPosition);

	/** Shows the preview tower on a cell (build mode). */
	void SetPreviewCell(const FIntPoint& Cell);

	void ClearPreview();

	/** Applies the valid/invalid preview material to all meshes of the preview tower. */
	void UpdatePreviewMaterial();

	void SelectTower(ATDTowerBase* Tower);

	/** Shows the range disc around a tower, or hides it with nullptr. */
	void ShowRangeIndicator(const ATDTowerBase* Tower);

	UFUNCTION()
	void HandleGoldChanged(int32 Gold);

	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	/** The app goes to the background (home button, call): pause so the player does not lose lives meanwhile. */
	void HandleApplicationWillDeactivate();

	/** Menu frame rate while paused or after the match ends, gameplay frame rate otherwise (DECISIONS #76). */
	void ApplyFrameRateLimit(bool bInMenu) const;

	void BroadcastBuildStateChanged();

protected:
	/** Input context with touch, mouse and camera bindings. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "TD|Input")
	TObjectPtr<UInputMappingContext> GameplayMappingContext;

	/** First finger (or left mouse button in the editor). Same action the camera uses for dragging. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Input")
	TObjectPtr<UInputAction> PrimaryTouchAction;

	/** Second finger: a pinch is never a tap. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Input")
	TObjectPtr<UInputAction> SecondaryTouchAction;

	/** A touch is a tap if the finger moved less than this fraction of the screen's shorter side (DECISIONS #57). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Input", meta = (ClampMin = "0.001", ClampMax = "0.5"))
	float TapMaxMoveScreenFraction = 0.04f;

	/** A touch is a tap if it was released within this time, seconds. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Input", meta = (ClampMin = "0.05"))
	float TapMaxDuration = 0.4f;

	/** Cell highlight shown in build mode. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Build")
	TSubclassOf<ATDGridOverlay> GridOverlayClass;

	/** Range disc around the selected tower and the build preview. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Build")
	TSubclassOf<ATDRangeIndicator> RangeIndicatorClass;

	/** Preview tower material when it can be built. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Build")
	TObjectPtr<UMaterialInterface> PreviewValidMaterial;

	/** Preview tower material when it cannot be built (occupied cell or not enough gold). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|Build")
	TObjectPtr<UMaterialInterface> PreviewInvalidMaterial;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDTowerData> BuildTowerData;

	UPROPERTY(Transient)
	TObjectPtr<ATDTowerBase> PreviewTower;

	UPROPERTY(Transient)
	TObjectPtr<ATDGridOverlay> GridOverlay;

	UPROPERTY(Transient)
	TObjectPtr<ATDRangeIndicator> RangeIndicator;

	UPROPERTY(Transient)
	TObjectPtr<ATDTowerBase> SelectedTower;

	FDelegateHandle DeactivateHandle;

	FIntPoint PreviewCell = FIntPoint::NoneValue;

	FVector2D TouchStartPosition = FVector2D::ZeroVector;

	double TouchStartTime = 0.0;

	/** False once the current touch moved too far, lasted too long or became a pinch. */
	bool bIsTapCandidate = false;
};
