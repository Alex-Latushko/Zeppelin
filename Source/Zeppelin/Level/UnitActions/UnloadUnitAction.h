// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Level/UnitActions/UnitAction.h"
#include "UnloadUnitAction.generated.h"

/**
 *
 */
UCLASS()
class ZEPPELIN_API UUnloadUnitAction : public UUnitAction
{
	GENERATED_BODY()

public:
	void Execute() override;
	bool IsAvailable() const override;
	bool CanExecute() const override;
};
