// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/ButtonForUnitAction.h"
#include "UnitActionsPanel.generated.h"


class ABaseUnit;

class UTextBlock;
class UWrapBox;

/**
 *
 */
UCLASS()
class ZEPPELIN_API UUnitActionsPanel : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitWithUnit(const ABaseUnit* unit);

protected:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* UnitNameTextBlock;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ActionPointsTextBlock;

	UPROPERTY(meta = (BindWidget))
	UWrapBox* UnitActionsWrapBox;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UButtonForUnitAction> ButtonWithIconClass;

	const FString mActionPointsText = TEXT("Action points : ");

	const ABaseUnit* mBaseUnit;
};
