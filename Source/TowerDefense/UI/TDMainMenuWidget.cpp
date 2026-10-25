#include "UI/TDMainMenuWidget.h"

#include "Components/Button.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Systems/TDCustomLevelSubsystem.h"
#include "UI/TDHUD.h"
#include "UI/TDMyLevelsWidget.h"
#include "UI/TDUILayoutWidget.h"

void UTDMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SettingsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSettingsClicked);
	PlayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandlePlayClicked);
	MyLevelsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMyLevelsClicked);

	UTDCustomLevelSubsystem* CustomLevels = GetGameInstance()->GetSubsystem<UTDCustomLevelSubsystem>();
	const bool bUnlocked = CustomLevels && CustomLevels->IsEditorUnlocked();
	MyLevelsButton->SetIsEnabled(bUnlocked);
	MyLevelsLockedText->SetVisibility(bUnlocked ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);

	// Back from the player's own level: straight to the list it was started from.
	if (CustomLevels && CustomLevels->ConsumeReturnToMyLevels() && bUnlocked)
	{
		HandleMyLevelsClicked();
	}
}

void UTDMainMenuWidget::HandleMyLevelsClicked()
{
	ATDHUD* TDHUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr;
	if (TDHUD && ensureMsgf(MyLevelsClass, TEXT("MyLevelsClass is not set in %s"), *GetName()))
	{
		TDHUD->PushWidget(ETDUILayer::Menu, MyLevelsClass);
	}
}

void UTDMainMenuWidget::HandlePlayClicked()
{
	if (ATDHUD* TDHUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr)
	{
		TDHUD->ShowLevelSelect();
	}
}

void UTDMainMenuWidget::HandleSettingsClicked()
{
	if (ATDHUD* TDHUD = GetOwningPlayer() ? GetOwningPlayer()->GetHUD<ATDHUD>() : nullptr)
	{
		TDHUD->ShowSettings();
	}
}
