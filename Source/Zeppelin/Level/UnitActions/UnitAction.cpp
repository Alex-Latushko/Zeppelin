// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/UnitActions/UnitAction.h"

#include "Level/Units/BaseUnit.h"

void UUnitAction::Initialize(ABaseUnit* ownerUnit)
{
	if (!ownerUnit) {
		ensureMsgf(false, TEXT("Nullptr owner for the action!"));
		return;
	}

	mOwner = ownerUnit;
}

bool UUnitAction::IsAvailable() const
{
	return true;
}

bool UUnitAction::CanExecute() const
{
	return true;
}

void UUnitAction::Execute()
{
}

const FText UUnitAction::GetTooltipeText() const
{
	return mTooltipeText;
}

UTexture2D* UUnitAction::GetIcon() const
{
	return mIcon;
}
