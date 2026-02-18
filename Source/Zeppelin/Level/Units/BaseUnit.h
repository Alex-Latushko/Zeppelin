// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "Level/EntityOnMap.h"
#include "Interfaces/SelectableInterface.h"
#include "TilesManagers/TerrainType.h"

#include "BaseUnit.generated.h"

class UPointLightComponent;

class UUnitMovementComponent;
class ABaseTile;
/**
 * 
 */
UCLASS()
class ZEPPELIN_API ABaseUnit : public AEntityOnMap, public ISelectableInterface
{
	GENERATED_BODY()

public:
	ABaseUnit();

	virtual void OnSelected() override;
	virtual void OnDeselected() override;

	void AddTileToMove(ABaseTile* tile);
	int GetMovementForTerrain(ETerrainType terrainType) const;

	bool IsPawnMoving() const;

protected:
	UPROPERTY(EditAnywhere)
	UPointLightComponent* pointLightComponent;

	UPROPERTY(EditAnywhere)
	UUnitMovementComponent* mUnitMovementComponent;
};
