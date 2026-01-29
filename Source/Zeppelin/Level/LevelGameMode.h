// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "LevelGameMode.generated.h"


class ISelectableInterface;

/**
 * 
 */
UCLASS()
class ZEPPELIN_API ALevelGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	static ALevelGameMode* GetGameModeForActor(AActor* actor);

	void SetSelectedObject(ISelectableInterface* newObject);
	ISelectableInterface* GetSelectedObject() const;
	

protected:
	ISelectableInterface* mSelectedObject;
};
