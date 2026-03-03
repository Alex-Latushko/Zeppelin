// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ResourceType.generated.h"

/**
 *
 */
UENUM(BlueprintType)
enum class EResourceType : uint8
{
	Food,
	Wood,
	Metal,
	Spice,
	Gold,
};
