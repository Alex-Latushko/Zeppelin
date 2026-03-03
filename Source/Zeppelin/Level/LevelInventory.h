// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"

#include "Level/ResourceType.h"
#include "LevelInventory.generated.h"

/**
 *
 */
UCLASS()
class ZEPPELIN_API ULevelInventory : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	ULevelInventory();
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	void AddResource(EResourceType resourceType, int32 amount);
	void SpendResource(EResourceType resourceType, int32 amount);
	int32 GetResource(EResourceType resourceType) const;
	bool HasEnoughOf(EResourceType resourceType, int32 amount) const;

protected:
	TMap<EResourceType, int32> mResources;
};
