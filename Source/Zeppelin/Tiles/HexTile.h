// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseTile.h"
#include "HexTile.generated.h"

class UStaticMeshComponent;

UCLASS()
class ZEPPELIN_API AHexTile : public ABaseTile
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHexTile();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "Tile")
	UStaticMeshComponent* mTerrainMesh;

	UPROPERTY(EditAnywhere)
	bool mNeedRandomRotateTerrainMesh = false;
};
