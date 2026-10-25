#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorEnemyChipWidget.generated.h"

class UImage;
class UTDEnemyData;
class UTextBlock;

/** Small enemy icon with a count ("×8") in the wave list of the level editor. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorEnemyChipWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetGroup(const UTDEnemyData* Enemy, int32 Count);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Icon;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountText;

	/** Count with a {Count} argument. Pick the ST_UI entry UI.Editor.EnemyCountFormat. */
	UPROPERTY(EditDefaultsOnly, Category = "TD|UI")
	FText CountFormat;
};
