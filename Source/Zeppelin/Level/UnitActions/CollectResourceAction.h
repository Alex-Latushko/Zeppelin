// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level/UnitActions/UnitAction.h"
#include "CollectResourceAction.generated.h"

enum class ETerrainType : uint8;
enum class EResourceType : uint8;

/**
 *
 */
UCLASS()
class ZEPPELIN_API UCollectResourceAction : public UUnitAction
{
	GENERATED_BODY()
public:
	void Execute() override;

protected:
	EResourceType GetResourceByTerrainType(ETerrainType terrainType) const;

	int32 GetAmountToCollect() const;

protected:
	int32 mBaseAmountToCollect = 1;
};
