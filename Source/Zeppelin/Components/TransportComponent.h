// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TransportComponent.generated.h"

class ABaseUnit;
class ABaseTile;

UCLASS( ClassGroup=(Zeppelin), meta=(BlueprintSpawnableComponent) )
class ZEPPELIN_API UTransportComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UTransportComponent();

	void LoadUnit(ABaseUnit* unit);
	void UnloadUnit(ABaseTile* toTile);
	bool CanLoadUnit(ABaseUnit* unit);
	int32 GetNumberOfUnitsOnBoard() const;
	ABaseUnit* GetSelectedUnitOnBoard();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	int32 GetCapacity() const;

protected:
	UPROPERTY(EditDefaultsOnly)
	int32 baseCapacity;

	UPROPERTY()
	ABaseUnit* mOwner;

	UPROPERTY()
	TArray<ABaseUnit*> mUnitsOnBoard;

	UPROPERTY()
	ABaseUnit* mSelectedUnitOnBoard;
};
