// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/UnitActions/SkipTurnAction.h"
#include "Level/Units/BaseUnit.h"

void USkipTurnAction::Execute()
{
	if (!mOwner) {
		ensureMsgf(false, TEXT("Action must be initialized before execute : no owner!"));
		return;
	}

	mOwner->ResetAllActionPoints();
}
