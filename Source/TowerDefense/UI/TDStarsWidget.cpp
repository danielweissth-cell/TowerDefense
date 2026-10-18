#include "UI/TDStarsWidget.h"

#include "Components/Image.h"

void UTDStarsWidget::SetStars(int32 Stars)
{
	UImage* const Images[] = {Star1, Star2, Star3};
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(Images); ++Index)
	{
		Images[Index]->SetColorAndOpacity(Index < Stars ? EarnedColor : MissingColor);
	}
}
