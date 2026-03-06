// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"

#include "Level/Input/MouseInputModeDataAsset.h"

#include "InteractionSettings.generated.h"

/**
 *
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Interaction Settings"))
class ZEPPELIN_API UInteractionSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, Config)
	TSoftObjectPtr<UMouseInputModeDataAsset> mMouseInputModeDataAsset;
};
