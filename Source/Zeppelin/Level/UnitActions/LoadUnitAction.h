// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level/UnitActions/UnitAction.h"
#include "LoadUnitAction.generated.h"

/**
 *
 */
UCLASS()
class ZEPPELIN_API ULoadUnitAction : public UUnitAction
{
	GENERATED_BODY()

public:
	void Execute() override;
};
