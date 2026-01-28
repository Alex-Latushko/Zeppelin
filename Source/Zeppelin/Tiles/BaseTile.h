// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "../Interfaces/SelectableInterface.h"

#include "BaseTile.generated.h"

class UStaticMeshComponent;

UENUM()
enum class ETileType : uint8
{
	INVALID,
	HEX,
	SQUARE,
	MAX UMETA(Hidden)
};

UENUM()
enum class EBiomType : uint8
{
	INVALID,
	GRASSLAND,
	DESERT,
	FOREST,
	MOUNTAINS,
	SWAMP,
	WATER,
	MAX UMETA(Hidden)
};

UCLASS()
class ZEPPELIN_API ABaseTile : public AActor, public ISelectableInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseTile();

	virtual void OnSelected() override;
	virtual void OnDeselected() override;

public:
	UPROPERTY(VisibleAnywhere);
	FIntPoint mIndexes = { 0, 0 };

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tile")
	UStaticMeshComponent* mMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tile")
	ETileType mTileType = ETileType::INVALID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tile")
	EBiomType mBiomType = EBiomType::INVALID;
};
