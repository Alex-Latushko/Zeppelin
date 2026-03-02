// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UnitActionsList.generated.h"


class UUnitAction;

/**
 *
 */
UCLASS(BlueprintType)
class ZEPPELIN_API UUnitActionsList : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TArray<TSubclassOf<UUnitAction>> UnitActions;
};
