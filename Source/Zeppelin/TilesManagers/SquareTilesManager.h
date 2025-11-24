// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "BaseTilesManager.h"
#include "../Tiles/SquareTile.h"
#include "SquareTilesManager.generated.h"

enum class CellTypes : uint8_t {
	Land = 0,
	DeepWater = 1,
	ShallowWater = 2
};

UCLASS()
class ZEPPELIN_API ASquareTilesManager : public ABaseTilesManager
{
	GENERATED_BODY()

public:
	ASquareTilesManager();

	virtual void Restart();

	// point with a good view on the whole map
	virtual FVector GetViewpoint() const;

	void SaveMap() const override;
	void LoadMap() override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void CreateInitialMap();
	void DrawMap();
	TSubclassOf<ASquareTile> CellTypeToTileType(CellTypes cellType) const;
	

	int32 CountNeighborsOfType(const TArray<TArray<CellTypes>>& map, int32 w, int32 h, CellTypes type, bool boundaryType = false);
	void CopyAuxMapToMainMap();
	void PrepareAutomotonMaps();
	void ProcessOneStepForAutomoton();
	void AddShallowWater();

	void OneStepDayNightRule();
	void OneStepSimpleRule();

protected:
	UPROPERTY(EditAnywhere, Category = "MapProperty")
	float mWaterProbability;

	UPROPERTY(EditAnywhere, Category = "TileTypes")
	TSubclassOf<ASquareTile> mGrasslandTileType;

	UPROPERTY(EditAnywhere, Category = "TileTypes")
	TSubclassOf<ASquareTile> mWaterTileType;

	UPROPERTY(EditAnywhere, Category = "TileTypes")
	TSubclassOf<ASquareTile> mShallowWaterTileType;

	UPROPERTY(EditAnywhere, Category = "CellularAutomaton")
	int32 mValueToTransform = 4;

	UPROPERTY(EditAnywhere, Category = "CellularAutomaton")
	bool mApplyAllSteps = true;

	UPROPERTY(EditAnywhere, Category = "CellularAutomaton")
	int32 mNumberOfSteps = 4;

	TArray<TArray<CellTypes>> mainMap;
	TArray<TArray<CellTypes>> auxMap;
};
