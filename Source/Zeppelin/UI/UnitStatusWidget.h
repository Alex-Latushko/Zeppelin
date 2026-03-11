// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UnitStatusWidget.generated.h"

class ABaseUnit;
class UUnitTransportStatusWidget;

/**
 * 
 */
UCLASS()
class ZEPPELIN_API UUnitStatusWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void Init(ABaseUnit* owner);
	void UpdateUnitStatus();

protected:
	UPROPERTY()
	ABaseUnit* mOwner;

	UPROPERTY(meta = (BindWidget))
	UUnitTransportStatusWidget* TransportStatusWidget;
};
