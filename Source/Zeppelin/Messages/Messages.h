// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Messages.generated.h"

class ABaseUnit;
/**
 * 
 */
USTRUCT()
struct FMapLoaded{
	GENERATED_BODY()
};

USTRUCT()
struct FTurnStarted {
	GENERATED_BODY()
};

USTRUCT()
struct FUnitActionPointChanged {
	GENERATED_BODY()

	ABaseUnit* mUnit;
};

USTRUCT()
struct FResourceAmountChanged {
	GENERATED_BODY()
};
