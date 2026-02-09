// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TilesManagers/TerrainType.h"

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

UCLASS()
class ZEPPELIN_API ABaseTile : public AActor
{
	GENERATED_BODY()
	
public:	
	static FIntPoint GetIndexesById(int id);
	static int32 GetIdByIndexes(FIntPoint indexes);

	// Sets default values for this actor's properties
	ABaseTile();

	void SetIndexes(int x, int y);
	FIntPoint GetIndexes() const;

	int GetId() const;
	ETerrainType GetTerrainType() const;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tile")
	UStaticMeshComponent* mMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tile")
	ETileType mTileType = ETileType::INVALID;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Tile")
	ETerrainType mTerrainType = ETerrainType::Invalid;

	int mId;

	UPROPERTY(VisibleAnywhere);
	FIntPoint mIndexes = { 0, 0 };
};
