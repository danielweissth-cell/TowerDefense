#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UI/TDUILayoutWidget.h"
#include "TDHUD.generated.h"

class ATDEnemyBase;
class UTDAnnouncementWidget;
class UTDFloatingTextWidget;
class UTDMatchResultWidget;
class UUserWidget;
enum class ETDMatchResult : uint8;

/**
 * Builds and owns the level's UI (DECISIONS #72): the layered root widget, the in-game HUD and the screens
 * opened over it. Widget classes are set in BP_TDHUD. Holds no game logic.
 */
UCLASS()
class TOWERDEFENSE_API ATDHUD : public AHUD
{
	GENERATED_BODY()

public:
	/** Creates a widget on a layer. Returns nullptr if the class is not set. */
	UUserWidget* PushWidget(ETDUILayer Layer, TSubclassOf<UUserWidget> WidgetClass);

	/** Removes a widget pushed earlier. */
	void RemoveWidget(UUserWidget* Widget);

	/** Opens the pause menu on the Menu layer (once). The game is paused by ATDPlayerController. */
	void ShowPauseMenu();

	void HidePauseMenu();

	/** Opens the settings screen on the Menu layer, over the main menu or the pause menu. */
	void ShowSettings();

	/** Opens the level select screen on the Menu layer (main menu only). */
	void ShowLevelSelect();

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleMatchEnded(ETDMatchResult Result);

	/** Shows "+N" over the place the gold came from. */
	UFUNCTION()
	void HandleGoldRewarded(int32 Amount, FVector WorldLocation);

	/** Shows "Miss!" over an enemy that dodged a projectile. */
	void HandleEnemyEvaded(ATDEnemyBase* Enemy);

	/** Announces the secret boss with SecretBossText. */
	void HandleSecretBossSpawned(ATDEnemyBase* Boss);

	/** Shows a floating text, reusing the oldest one when MaxFloatingTexts are on screen. */
	void ShowFloatingText(const FText& Text, const FVector& WorldLocation);

	/** Creates the debug menu and turns cheats on. Does nothing in Shipping builds (DECISIONS #67). */
	void CreateDebugMenu();

protected:
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDUILayoutWidget> LayoutClass;

	/** In-game HUD shown on the Game layer for the whole level. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> GameHUDClass;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> PauseMenuClass;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> SettingsClass;

	/** Set on the main menu HUD only. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> LevelSelectClass;

	/** Debug menu with cheat buttons, over the whole UI. Not created in Shipping builds. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> DebugMenuClass;

	/** Victory / defeat screen. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDMatchResultWidget> MatchResultClass;

	/** Tutorial hint on the Game layer; it hides itself when no tutorial runs. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UUserWidget> TutorialHintClass;

	/** "+N" over a killed enemy. Not set = no floating gold. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDFloatingTextWidget> FloatingTextClass;

	/** Text of the floating gold, with a {Gold} argument. From ST_UI. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText GoldRewardFormat;

	/** Floating text over an enemy that dodged a projectile. Pick the ST_UI entry UI.HUD.Evaded. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText EvadedText;

	/** Big text over the battle (the secret boss coming). */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDAnnouncementWidget> AnnouncementClass;

	/** Announced when the secret boss comes. Pick the ST_UI entry UI.HUD.SecretBoss. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText SecretBossText;

	/** More kills at once reuse the oldest text, so a big wave does not flood the screen. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI", meta = (ClampMin = "1"))
	int32 MaxFloatingTexts = 12;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDUILayoutWidget> Layout;

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> PauseMenu;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UTDFloatingTextWidget>> FloatingTexts;

	/** Floating text reused next when all are busy. */
	int32 NextFloatingTextIndex = 0;
};
