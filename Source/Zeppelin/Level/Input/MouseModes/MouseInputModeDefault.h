// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level/Input/MouseModes/BaseMouseInputMode.h"
#include "MouseInputModeDefault.generated.h"

/**
 *
 */
UCLASS()
class ZEPPELIN_API UMouseInputModeDefault : public UBaseMouseInputMode
{
	GENERATED_BODY()

public:
	UMouseInputModeDefault();

	virtual void OnLeftButtonClicked() override;
	virtual void OnRightButtonClicked() override;
};
