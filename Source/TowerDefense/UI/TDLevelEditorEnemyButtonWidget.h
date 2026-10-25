#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDLevelEditorEnemyButtonWidget.generated.h"

class UButton;
class UImage;
class UTDEnemyData;

DECLARE_DELEGATE_OneParam(FTDOnEnemyClicked, UTDEnemyData* /*Enemy*/);

/** Button with an enemy's icon in a wave group of the level editor: picks that enemy for the group. */
UCLASS(Abstract)
class TOWERDEFENSE_API UTDLevelEditorEnemyButtonWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetEnemy(UTDEnemyData* InEnemy);

	UTDEnemyData* GetEnemy() const { return Enemy; }

	/** The group's enemy shows as the pressed (disabled) button. */
	void SetSelected(bool bSelected);

	FTDOnEnemyClicked OnEnemyClicked;

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleClicked();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Icon;

private:
	UPROPERTY(Transient)
	TObjectPtr<UTDEnemyData> Enemy;
};
