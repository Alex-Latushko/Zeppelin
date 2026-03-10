// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "queue"

#include "Components/ActorComponent.h"

#include "TilesManagers/TerrainType.h"
#include "Tiles/BaseTile.h"

#include "UnitMovementComponent.generated.h"

class ABaseUnit;


UCLASS( ClassGroup=(Zeppelin), meta=(BlueprintSpawnableComponent) )
class ZEPPELIN_API UUnitMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UUnitMovementComponent();

	void AddTileToMove(ABaseTile* tile);
	void SetNextTileToMove(ABaseTile* nextTile);
	int GetMovementForTerrain(ETerrainType terrainType) const;

	void CleanMovePath();
	bool IsUnitMoving() const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void Move(float DeltaTime);

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	ABaseUnit* mOwner;

	UPROPERTY(EditAnywhere)
	TMap<ETerrainType, int32> mMovementPerTerrain;

	UPROPERTY(EditAnywhere)
	float movementSpeed = 100;

	bool isMoving = false;

	FVector mLocationToMove;
	std::queue<ABaseTile*> mTilesToMove;
};
