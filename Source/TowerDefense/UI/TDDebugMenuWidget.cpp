#include "UI/TDDebugMenuWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Core/TDCheatManager.h"
#include "Data/TDDebugMenuData.h"
#include "GameFramework/PlayerController.h"
#include "TowerDefense.h"
#include "UI/TDDebugMenuButtonWidget.h"

namespace TDDebugMenu
{
	/** Enemy counts of the spawn buttons. */
	constexpr int32 SpawnCounts[] = {1, 5};
}

void UTDDebugMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ToggleButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleToggleClicked);
	MenuPanel->SetVisibility(ESlateVisibility::Collapsed);
	CreateTabs();
	ShowSection(0);
}

void UTDDebugMenuWidget::HandleToggleClicked()
{
	const bool bIsOpen = MenuPanel->GetVisibility() != ESlateVisibility::Collapsed;
	MenuPanel->SetVisibility(bIsOpen ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
}

void UTDDebugMenuWidget::CreateTabs()
{
	TabList->ClearChildren();
	TabButtons.Reset();
	if (!ensureMsgf(MenuData && ButtonClass, TEXT("MenuData or ButtonClass is not set in %s"), *GetClass()->GetName()))
	{
		return;
	}

	for (const FTDDebugMenuSection& Section : MenuData->Sections)
	{
		if (UTDDebugMenuButtonWidget* TabButton = CreateButton(Section.Title, TabList))
		{
			TabButton->OnButtonClicked.AddUniqueDynamic(this, &ThisClass::HandleTabClicked);
			TabButtons.Add(TabButton);
		}
	}
}

void UTDDebugMenuWidget::HandleTabClicked(UTDDebugMenuButtonWidget* ClickedButton)
{
	ShowSection(TabButtons.IndexOfByKey(ClickedButton));
}

void UTDDebugMenuWidget::ShowSection(int32 SectionIndex)
{
	EntryList->ClearChildren();
	ButtonCommands.Reset();
	if (!MenuData || !MenuData->Sections.IsValidIndex(SectionIndex))
	{
		return;
	}

	for (int32 TabIndex = 0; TabIndex < TabButtons.Num(); ++TabIndex)
	{
		TabButtons[TabIndex]->SetSelected(TabIndex == SectionIndex);
	}

	const FTDDebugMenuSection& Section = MenuData->Sections[SectionIndex];
	const APlayerController* PlayerController = GetOwningPlayer();
	const UTDCheatManager* CheatManager = PlayerController ? Cast<UTDCheatManager>(PlayerController->CheatManager) : nullptr;
	if (Section.bAddEnemySpawnButtons && CheatManager)
	{
		for (const FString& EnemyName : CheatManager->GetDebugEnemyNames())
		{
			for (const int32 Count : TDDebugMenu::SpawnCounts)
			{
				AddCommandButton(FString::Printf(TEXT("+%d %s"), Count, *EnemyName),
					FString::Printf(TEXT("TDSpawnEnemies %d %s"), Count, *EnemyName));
			}
		}
	}

	for (const FTDDebugMenuEntry& Entry : Section.Entries)
	{
		AddCommandButton(Entry.Label, Entry.Command);
	}
}

UTDDebugMenuButtonWidget* UTDDebugMenuWidget::CreateButton(const FString& InLabel, UPanelWidget* Parent)
{
	UTDDebugMenuButtonWidget* NewButton = CreateWidget<UTDDebugMenuButtonWidget>(this, ButtonClass);
	if (IsValid(NewButton))
	{
		Parent->AddChild(NewButton);
		NewButton->SetLabel(InLabel);
	}
	return NewButton;
}

void UTDDebugMenuWidget::AddCommandButton(const FString& InLabel, const FString& Command)
{
	if (UTDDebugMenuButtonWidget* CommandButton = CreateButton(InLabel, EntryList))
	{
		CommandButton->OnButtonClicked.AddUniqueDynamic(this, &ThisClass::HandleCommandClicked);
		ButtonCommands.Add(CommandButton, Command);
	}
}

void UTDDebugMenuWidget::HandleCommandClicked(UTDDebugMenuButtonWidget* ClickedButton)
{
	const FString* Command = ButtonCommands.Find(ClickedButton);
	APlayerController* PlayerController = GetOwningPlayer();
	if (!Command || !PlayerController)
	{
		return;
	}

	UE_LOG(LogTD, Log, TEXT("Debug menu: %s"), **Command);
	PlayerController->ConsoleCommand(*Command);
}
