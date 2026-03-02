// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "UnitAction.generated.h"

class UTexture2D;

class ABaseUnit;

/**
 *
 */
UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced)
class ZEPPELIN_API UUnitAction : public UObject
{
	GENERATED_BODY()

public:
	virtual void Initialize(ABaseUnit* ownerUnit);
	virtual bool IsAvailable() const;
	virtual bool CanExecute() const;
	virtual void Execute();

	const FText GetTooltipeText() const;
	UTexture2D* GetIcon() const;

protected:
	ABaseUnit* mOwner;

	UPROPERTY(EditAnywhere)
	FText mTooltipeText;

	UPROPERTY(EditAnywhere)
	UTexture2D* mIcon;
};
