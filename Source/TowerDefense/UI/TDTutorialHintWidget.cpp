#include "UI/TDTutorialHintWidget.h"

#include "Blueprint/SlateBlueprintLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Core/TDGameplayTags.h"
#include "Data/TDTutorialData.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Systems/TDSpawnSubsystem.h"
#include "Systems/TDTutorialSubsystem.h"
#include "Towers/TDTowerBase.h"

void UTDTutorialHintWidget::NativeConstruct()
{
	Super::NativeConstruct();

	NextButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNextClicked);
	SkipButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSkipClicked);

	Tutorial = GetWorld() ? GetWorld()->GetSubsystem<UTDTutorialSubsystem>() : nullptr;
	if (Tutorial.IsValid())
	{
		Tutorial->OnTutorialChanged.AddUniqueDynamic(this, &ThisClass::Refresh);
	}
	Refresh();
}

void UTDTutorialHintWidget::NativeDestruct()
{
	if (Tutorial.IsValid())
	{
		Tutorial->OnTutorialChanged.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UTDTutorialHintWidget::Refresh()
{
	const FTDTutorialStep* Step = Tutorial.IsValid() ? Tutorial->GetCurrentStep() : nullptr;
	SetVisibility(Step ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	if (!Step)
	{
		return;
	}

	MessageText->SetText(Step->Message);
	NextButton->SetVisibility(Step->CompleteOn.IsValid() ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	NextLabel->SetText(Tutorial->IsLastStep() ? DoneText : NextText);
	// Skipping makes no sense on the last hint: Done closes it.
	SkipButton->SetVisibility(Tutorial->IsLastStep() ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);

	const FName* WidgetName = PointerWidgetNames.Find(Step->Pointer);
	PointerWidget = WidgetName ? FindHudWidget(*WidgetName) : nullptr;
	UpdatePointer();
}

void UTDTutorialHintWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	PointerTime += InDeltaTime;
	UpdatePointer();
}

void UTDTutorialHintWidget::UpdatePointer()
{
	const FTDTutorialStep* Step = Tutorial.IsValid() ? Tutorial->GetCurrentStep() : nullptr;
	FVector2D Tip;
	if (!Step || !FindPointerTarget(Step->Pointer, Tip))
	{
		PointerArrow->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	PointerArrow->SetVisibility(ESlateVisibility::HitTestInvisible);
	Tip.Y -= PointerBobHeight * FMath::Abs(FMath::Sin(PointerTime * PointerBobRate * PI));
	if (UCanvasPanelSlot* ArrowSlot = Cast<UCanvasPanelSlot>(PointerArrow->Slot))
	{
		ArrowSlot->SetPosition(Tip);
	}
}

bool UTDTutorialHintWidget::FindPointerTarget(FGameplayTag Pointer, FVector2D& OutLocal) const
{
	if (!Pointer.IsValid())
	{
		return false;
	}

	const FGeometry& LayerGeometry = PointerLayer->GetCachedGeometry();
	if (Pointer == TDGameplayTags::Tutorial_Pointer_Tower)
	{
		const UTDSpawnSubsystem* SpawnSubsystem = GetWorld() ? GetWorld()->GetSubsystem<UTDSpawnSubsystem>() : nullptr;
		const APlayerController* PlayerController = GetOwningPlayer();
		if (!SpawnSubsystem || !PlayerController || SpawnSubsystem->GetActiveTowers().IsEmpty())
		{
			return false;
		}

		const FVector Location = SpawnSubsystem->GetActiveTowers()[0]->GetActorLocation()
			+ FVector(0.0f, 0.0f, TowerPointerHeight);
		FVector2D ScreenPosition;
		if (!PlayerController->ProjectWorldLocationToScreen(Location, ScreenPosition, true))
		{
			return false;
		}
		USlateBlueprintLibrary::ScreenToWidgetLocal(this, LayerGeometry, ScreenPosition, OutLocal);
		return true;
	}

	// The widget and every widget it is inside must be visible.
	for (const UWidget* Widget = PointerWidget.Get(); ; )
	{
		if (!Widget)
		{
			return false;
		}
		if (!Widget->IsVisible())
		{
			return false;
		}
		if (Widget->GetParent())
		{
			Widget = Widget->GetParent();
			continue;
		}
		const UWidgetTree* Tree = Cast<UWidgetTree>(Widget->GetOuter());
		const UUserWidget* Owner = Tree ? Cast<UUserWidget>(Tree->GetOuter()) : nullptr;
		if (!Owner || Owner->IsInViewport() || Owner == this)
		{
			break;
		}
		Widget = Owner;
	}

	const FGeometry& TargetGeometry = PointerWidget->GetCachedGeometry();
	OutLocal = LayerGeometry.AbsoluteToLocal(TargetGeometry.GetAbsolutePositionAtCoordinates(FVector2D(0.5f, 0.0f)));
	return true;
}

UWidget* UTDTutorialHintWidget::FindHudWidget(FName WidgetName) const
{
	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(const_cast<UTDTutorialHintWidget*>(this), Widgets,
		UUserWidget::StaticClass(), false);
	for (const UUserWidget* Widget : Widgets)
	{
		if (UWidget* Found = Widget->WidgetTree ? Widget->WidgetTree->FindWidget(WidgetName) : nullptr)
		{
			return Found;
		}
	}
	return nullptr;
}

void UTDTutorialHintWidget::HandleNextClicked()
{
	if (Tutorial.IsValid())
	{
		Tutorial->ContinueStep();
	}
}

void UTDTutorialHintWidget::HandleSkipClicked()
{
	if (Tutorial.IsValid())
	{
		Tutorial->Skip();
	}
}
