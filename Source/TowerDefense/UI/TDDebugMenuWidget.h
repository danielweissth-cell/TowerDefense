#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDDebugMenuWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDDebugMenuButtonWidget;
class UTDDebugMenuData;

/**
 * In-game debug menu (DECISIONS #67): a DEBUG button opens tabs of buttons that run cheat console commands.
 * Created by ATDPlayerController in non-Shipping builds only. Holds no game logic: the cheats live in UTDCheatManager.
 */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDDebugMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleToggleClicked();

	UFUNCTION()
	void HandleTabClicked(UTDDebugMenuButtonWidget* ClickedButton);

	UFUNCTION()
	void HandleCommandClicked(UTDDebugMenuButtonWidget* ClickedButton);

	void CreateTabs();

	/** Fills the entry list with the buttons of a section. */
	void ShowSection(int32 SectionIndex);

	UTDDebugMenuButtonWidget* CreateButton(const FString& InLabel, UPanelWidget* Parent);

	void AddCommandButton(const FString& InLabel, const FString& Command);

protected:
	/** Opens and closes the menu panel. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ToggleButton;

	/** The panel with tabs and buttons; collapsed while the menu is closed. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> MenuPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> TabList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> EntryList;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TObjectPtr<UTDDebugMenuData> MenuData;

	UPROPERTY(EditDefaultsOnly, Category = "TD|Debug")
	TSubclassOf<UTDDebugMenuButtonWidget> ButtonClass;

private:
	UPROPERTY(Transient)
	TArray<TObjectPtr<UTDDebugMenuButtonWidget>> TabButtons;

	/** Console command of every button in the entry list. */
	UPROPERTY(Transient)
	TMap<TObjectPtr<UTDDebugMenuButtonWidget>, FString> ButtonCommands;
};
