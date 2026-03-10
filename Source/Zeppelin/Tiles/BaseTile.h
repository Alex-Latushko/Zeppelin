// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TilesManagers/TerrainType.h"
#include "Interfaces/SelectableInterface.h"

#include "BaseTile.generated.h"

class UStaticMeshComponent;
class AEntityOnMap;
class ABaseUnit;
class AAirUnit;
class ALandUnit;

UENUM()
enum class ETileType : uint8
{
	INVALID,
	HEX,
	SQUARE,
	MAX UMETA(Hidden)
};

UCLASS()
class ZEPPELIN_API ABaseTile : public AActor, public ISelectableInterface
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

	virtual void OnSelected() override;

	bool IsTileEmpty() const;
	AEntityOnMap* GetEntityOnTile() const;
	void GetAllUnitsOnTile(TArray<ABaseUnit*>& units);

	bool CanUnitEnterTile(const ABaseUnit* newUnit);
	bool HasSpaceForUnit(const ABaseUnit* newUnit);
	void SetUnitForTile(ABaseUnit* newUnit);
	void RemoveUnitFromTile(ABaseUnit* newUnit);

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

	AAirUnit* mAirUnit;

	ALandUnit* mLandUnit;
};
