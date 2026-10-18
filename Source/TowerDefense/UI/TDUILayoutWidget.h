#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDUILayoutWidget.generated.h"

class UPanelWidget;

/** Screen layers, bottom to top (DECISIONS #72). */
UENUM(BlueprintType)
enum class ETDUILayer : uint8
{
	/** In-game HUD. */
	Game,
	/** Pause, match result, settings. */
	Menu,
	/** Dialogs over everything. */
	Modal
};

/** Root widget of the screen: one full-screen panel per ETDUILayer. Created by ATDHUD. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDUILayoutWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Adds a widget on top of a layer. */
	void AddToLayer(ETDUILayer Layer, UUserWidget* Widget);

	UPanelWidget* GetLayerPanel(ETDUILayer Layer) const;

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> GameLayer;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> MenuLayer;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> ModalLayer;
};
