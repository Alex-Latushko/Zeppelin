// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level/Input/MouseModes/BaseMouseInputMode.h"
#include "MouseInputModeLoadUnit.generated.h"

class ABaseUnit;

/**
 *
 */
UCLASS()
class ZEPPELIN_API UMouseInputModeLoadUnit : public UBaseMouseInputMode
{
	GENERATED_BODY()

public:
	UMouseInputModeLoadUnit();

	virtual void OnLeftButtonClicked() override;
	virtual void OnRightButtonClicked() override;

protected:
	bool IsCurrentTileSuitable() override;

protected:
	TArray<ABaseUnit*> mUnitsOnTile;
};
