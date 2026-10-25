#include "UI/TDMyLevelsWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Core/TDProjectSettings.h"
#include "Engine/GameInstance.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "Systems/TDProgressSubsystem.h"
#include "UI/TDLevelEditorSizeButtonWidget.h"
#include "UI/TDMyLevelSlotWidget.h"
#include "UI/TDMyLevelsEraButtonWidget.h"

void UTDMyLevelsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackClicked);
	CreateBackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCreateBackClicked);
	ConfirmYesButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmYesClicked);
	ConfirmNoButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleConfirmNoClicked);
	ConfirmPanel->SetVisibility(ESlateVisibility::Collapsed);
	ShowCreateStep(false, false);

	UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!CustomLevels || !Progress
		|| !ensureMsgf(SlotClass && EraButtonClass && SizeButtonClass, TEXT("Widget classes are not set in %s"), *GetName()))
	{
		return;
	}
	LevelsChangedHandle = CustomLevels->OnCustomLevelsChanged.AddUObject(this, &ThisClass::Refresh);

	SlotList->ClearChildren();
	for (int32 Slot = 0; Slot < CustomLevels->GetSlotCount(); ++Slot)
	{
		UTDMyLevelSlotWidget* SlotWidget = CreateWidget<UTDMyLevelSlotWidget>(this, SlotClass);
		SlotWidget->OnCreateClicked.BindUObject(this, &ThisClass::HandleCreateClicked);
		SlotWidget->OnDeleteClicked.BindUObject(this, &ThisClass::HandleDeleteClicked);
		SlotList->AddChild(SlotWidget);
	}
	EraList->ClearChildren();
	for (UTDEraData* Era : Progress->GetEras())
	{
		UTDMyLevelsEraButtonWidget* EraButton = CreateWidget<UTDMyLevelsEraButtonWidget>(this, EraButtonClass);
		EraButton->SetEra(Era);
		EraButton->OnEraClicked.BindUObject(this, &ThisClass::HandleEraClicked);
		EraList->AddChild(EraButton);
	}
	SizeList->ClearChildren();
	for (const FIntPoint& Size : GetDefault<UTDProjectSettings>()->CustomLevelGridSizes)
	{
		UTDLevelEditorSizeButtonWidget* SizeButton = CreateWidget<UTDLevelEditorSizeButtonWidget>(this, SizeButtonClass);
		SizeButton->SetSize(Size);
		SizeButton->OnSizeClicked.BindUObject(this, &ThisClass::HandleSizeClicked);
		SizeList->AddChild(SizeButton);
	}
	Refresh();
}

void UTDMyLevelsWidget::NativeDestruct()
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->OnCustomLevelsChanged.Remove(LevelsChangedHandle);
	}

	Super::NativeDestruct();
}

void UTDMyLevelsWidget::Refresh()
{
	for (int32 Slot = 0; Slot < SlotList->GetChildrenCount(); ++Slot)
	{
		CastChecked<UTDMyLevelSlotWidget>(SlotList->GetChildAt(Slot))->SetSlot(Slot);
	}
}

void UTDMyLevelsWidget::ShowCreateStep(bool bShowEras, bool bShowSizes)
{
	CreatePanel->SetVisibility(bShowEras || bShowSizes ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	EraPanel->SetVisibility(bShowEras ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	SizePanel->SetVisibility(bShowSizes ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}

void UTDMyLevelsWidget::HandleCreateClicked(int32 Slot)
{
	PendingSlot = Slot;
	PendingEra = nullptr;
	ShowCreateStep(true, false);
}

void UTDMyLevelsWidget::HandleEraClicked(UTDEraData* Era)
{
	PendingEra = Era;
	ShowCreateStep(false, true);
}

void UTDMyLevelsWidget::HandleSizeClicked(FIntPoint Size)
{
	UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	ShowCreateStep(false, false);
	if (CustomLevels && CustomLevels->CreateLevel(PendingSlot, PendingEra, Size))
	{
		CustomLevels->EditLevel(PendingSlot);
	}
}

void UTDMyLevelsWidget::HandleCreateBackClicked()
{
	// From the board sizes back to the eras, from the eras back to the slots.
	const bool bOnSizes = SizePanel->GetVisibility() != ESlateVisibility::Collapsed;
	ShowCreateStep(bOnSizes, false);
}

void UTDMyLevelsWidget::HandleDeleteClicked(int32 Slot)
{
	PendingSlot = Slot;
	ConfirmPanel->SetVisibility(ESlateVisibility::Visible);
}

void UTDMyLevelsWidget::HandleConfirmYesClicked()
{
	ConfirmPanel->SetVisibility(ESlateVisibility::Collapsed);
	if (UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->DeleteLevel(PendingSlot);
	}
}

void UTDMyLevelsWidget::HandleConfirmNoClicked()
{
	ConfirmPanel->SetVisibility(ESlateVisibility::Collapsed);
}

void UTDMyLevelsWidget::HandleBackClicked()
{
	RemoveFromParent();
}
