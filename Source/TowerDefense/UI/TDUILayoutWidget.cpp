#include "UI/TDUILayoutWidget.h"

#include "Components/OverlaySlot.h"
#include "Components/PanelWidget.h"

void UTDUILayoutWidget::AddToLayer(ETDUILayer Layer, UUserWidget* Widget)
{
	UPanelWidget* Panel = GetLayerPanel(Layer);
	if (!Panel || !IsValid(Widget))
	{
		return;
	}

	// Screens fill their layer; each places its own content inside.
	if (UOverlaySlot* OverlaySlot = Cast<UOverlaySlot>(Panel->AddChild(Widget)))
	{
		OverlaySlot->SetHorizontalAlignment(HAlign_Fill);
		OverlaySlot->SetVerticalAlignment(VAlign_Fill);
	}
}

UPanelWidget* UTDUILayoutWidget::GetLayerPanel(ETDUILayer Layer) const
{
	switch (Layer)
	{
	case ETDUILayer::Game:
		return GameLayer;
	case ETDUILayer::Menu:
		return MenuLayer;
	case ETDUILayer::Modal:
		return ModalLayer;
	}
	return nullptr;
}
