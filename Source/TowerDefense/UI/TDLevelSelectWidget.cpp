#include "UI/TDLevelSelectWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Data/TDEraData.h"
#include "Data/TDLevelData.h"
#include "Engine/GameInstance.h"
#include "Systems/TDProgressSubsystem.h"
#include "UI/TDLevelButtonWidget.h"

void UTDLevelSelectWidget::NativeConstruct()
{
	Super::NativeConstruct();

	PreviousEraButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePreviousEraClicked);
	NextEraButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNextEraClicked);
	BackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackClicked);

	// Open on the latest era the player has reached.
	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	int32 StartEra = 0;
	if (Progress)
	{
		const TArray<TObjectPtr<UTDEraData>>& Eras = Progress->GetEras();
		for (int32 Index = 0; Index < Eras.Num(); ++Index)
		{
			if (!Eras[Index]->Levels.IsEmpty() && Progress->IsLevelUnlocked(Eras[Index]->Levels[0]))
			{
				StartEra = Index;
			}
		}
	}
	ShowEra(StartEra);
}

void UTDLevelSelectWidget::ShowEra(int32 NewEraIndex)
{
	const UTDProgressSubsystem* Progress = GetGameInstance()->GetSubsystem<UTDProgressSubsystem>();
	if (!Progress || !Progress->GetEras().IsValidIndex(NewEraIndex)
		|| !ensureMsgf(LevelButtonClass, TEXT("LevelButtonClass is not set")))
	{
		return;
	}

	EraIndex = NewEraIndex;
	const TArray<TObjectPtr<UTDEraData>>& Eras = Progress->GetEras();
	const UTDEraData* Era = Eras[EraIndex];
	EraText->SetText(Era->DisplayName);
	PreviousEraButton->SetIsEnabled(EraIndex > 0);
	NextEraButton->SetIsEnabled(EraIndex + 1 < Eras.Num());
	ComingSoonText->SetVisibility(Era->Levels.IsEmpty() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);

	LevelList->ClearChildren();
	for (int32 Index = 0; Index < Era->Levels.Num(); ++Index)
	{
		UTDLevelData* Level = Era->Levels[Index];
		UTDLevelButtonWidget* LevelButton = CreateWidget<UTDLevelButtonWidget>(this, LevelButtonClass);
		if (IsValid(Level) && IsValid(LevelButton))
		{
			LevelList->AddChild(LevelButton);
			LevelButton->SetLevel(Level, Index + 1, Progress->GetLevelStars(Level), Progress->IsLevelUnlocked(Level));
		}
	}
}

void UTDLevelSelectWidget::HandlePreviousEraClicked()
{
	ShowEra(EraIndex - 1);
}

void UTDLevelSelectWidget::HandleNextEraClicked()
{
	ShowEra(EraIndex + 1);
}

void UTDLevelSelectWidget::HandleBackClicked()
{
	RemoveFromParent();
}
