// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "MouseInputModeDataAsset.generated.h"

/**
 *
 */
UCLASS()
class ZEPPELIN_API UMouseInputModeDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AActor> DefaultHexFrameClass;
};
