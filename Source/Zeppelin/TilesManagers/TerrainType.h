// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TerrainType.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class ETerrainType : uint8
{
	Invalid,
	Grassland,
	Desert,
	Forest,
	Mountain,
	Swamp,
	Water,
	Max UMETA(Hidden)
};
