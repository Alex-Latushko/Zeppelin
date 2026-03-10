// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level/Input/MouseModes/BaseMouseInputMode.h"
#include "MouseInputModeUnloadUnit.generated.h"

class UTransportComponent;

/**
 *
 */
UCLASS()
class ZEPPELIN_API UMouseInputModeUnloadUnit : public UBaseMouseInputMode
{
	GENERATED_BODY()

public:
	UMouseInputModeUnloadUnit();

	virtual void OnLeftButtonClicked() override;
	virtual void OnRightButtonClicked() override;
	virtual void EnterMode(APlayerController* playerController);

protected:
	bool IsCurrentTileSuitable() override;
	void CheckTransportComponent();

protected:
	UTransportComponent* mTransportComponent;
};
