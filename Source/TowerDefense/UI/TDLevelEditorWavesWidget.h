#pragma once

#include "CoreMinimal.h"
#include "UI/TDLevelEditorModalWidget.h"
#include "TDLevelEditorWavesWidget.generated.h"

class UButton;
class UPanelWidget;
class UTDLevelEditorGroupWidget;
class UTDLevelEditorWaveButtonWidget;
class UTextBlock;

/** Waves window of the level editor: the list of waves on the left, the groups of the open wave on the right. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorWavesWidget : public UTDLevelEditorModalWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void Refresh();

	UFUNCTION()
	void HandleAddWaveClicked();

	UFUNCTION()
	void HandleRemoveWaveClicked();

	UFUNCTION()
	void HandleAddGroupClicked();

	UFUNCTION()
	void HandleCloseClicked();

	void HandleWaveClicked(int32 WaveIndex);

protected:
	/** Gets a WaveButtonClass button per wave. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> WaveList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> AddWaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> RemoveWaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WaveTitle;

	/** Gets a GroupClass row per group of the open wave. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UPanelWidget> GroupList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> AddGroupButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorWaveButtonWidget> WaveButtonClass;

	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	TSubclassOf<UTDLevelEditorGroupWidget> GroupClass;

	/** Title of the open wave with a {Number} argument. Pick the ST_UI entry UI.Editor.WaveTitle. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText WaveTitleFormat;

private:
	/** Wave whose groups are shown (window state only, not part of the level). */
	int32 OpenWave = 0;
};
