#include "UI/TDMyLevelSlotWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/TDEraData.h"
#include "Engine/GameInstance.h"
#include "Systems/TDCustomLevelRules.h"
#include "Systems/TDCustomLevelSubsystem.h"

void UTDMyLevelSlotWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PlayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlayClicked);
	EditButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleEditClicked);
	DeleteButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleDeleteClicked);
	CreateButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleCreateClicked);
}

void UTDMyLevelSlotWidget::SetSlot(int32 InSlot)
{
	Slot = InSlot;
	const UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const FTDCustomLevel* Level = CustomLevels ? CustomLevels->GetLevel(Slot) : nullptr;
	const bool bIsUsed = Level && Level->IsUsed();
	LevelPanel->SetVisibility(bIsUsed ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	EmptyPanel->SetVisibility(bIsUsed ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
	if (!bIsUsed)
	{
		return;
	}

	FFormatNamedArguments NameArguments;
	NameArguments.Add(TEXT("Number"), FText::AsNumber(Slot + 1));
	NameText->SetText(Level->Name.IsEmpty() ? FText::Format(DefaultNameFormat, NameArguments) : Level->Name);

	FFormatNamedArguments InfoArguments;
	InfoArguments.Add(TEXT("Era"), Level->Era->DisplayName);
	InfoArguments.Add(TEXT("Width"), FText::AsNumber(Level->GridSize.X));
	InfoArguments.Add(TEXT("Height"), FText::AsNumber(Level->GridSize.Y));
	InfoArguments.Add(TEXT("Waves"), Level->Waves.Num());
	InfoText->SetText(FText::Format(InfoFormat, InfoArguments));

	const bool bIsReady = FTDCustomLevelRules::GetProblems(*Level).IsEmpty();
	NotReadyText->SetVisibility(bIsReady ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	PlayButton->SetIsEnabled(bIsReady);
}

void UTDMyLevelSlotWidget::HandlePlayClicked()
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->PlayLevel(Slot);
	}
}

void UTDMyLevelSlotWidget::HandleEditClicked()
{
	if (UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>())
	{
		CustomLevels->EditLevel(Slot);
	}
}

void UTDMyLevelSlotWidget::HandleDeleteClicked()
{
	OnDeleteClicked.ExecuteIfBound(Slot);
}

void UTDMyLevelSlotWidget::HandleCreateClicked()
{
	OnCreateClicked.ExecuteIfBound(Slot);
}
