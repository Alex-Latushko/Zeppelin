// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Level/Input/MouseModes/MouseInputModeType.h"
#include "Level/HexFrame.h"
#include "MouseInputModeDataAsset.generated.h"

/**
 *
 */
UCLASS()
class ZEPPELIN_API UMouseInputModeDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AHexFrame> DefaultHexFrameClass;

	UPROPERTY(EditDefaultsOnly)
	FColor InactiveTileColor;

	UPROPERTY(EditDefaultsOnly)
	TMap<EMouseInputModeType, FColor> ActiveTileColors;
};
