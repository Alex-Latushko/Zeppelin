// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MouseInputModeType.generated.h"

/**
 *
 */
UENUM(BlueprintType)
enum class EMouseInputModeType : uint8
{
	Default,
	MoveUnit,
	LoadUnit,
	UnloadUnit
};
