// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UnitTransportStatusWidget.generated.h"

class UTextBlock;
class ABaseUnit;

/**
 * 
 */
UCLASS()
class ZEPPELIN_API UUnitTransportStatusWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Init(ABaseUnit* owner);
	void UpdateTransportStatus();

protected:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* UnitsOnBoardTextBlock;

	UPROPERTY()
	ABaseUnit* mOwner;
};
