// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "BaseTilesManager.h"
#include "../MapGenerator/map_func.hpp"
#include "../Tiles/HexTile.h"
#include "TerrainType.h"

#include "HexTilesManager.generated.h"


//DECLARE_STATS_GROUP(TEXT("MyCustom"), STATGROUP_MyCustom, STATCAT_Advanced);
//
//DECLARE_CYCLE_STAT(TEXT("Restart Call"), STAT_RestartCall, STATGROUP_MyCustom);
//SCOPE_CYCLE_COUNTER(STAT_RestartCall); -in the cpp file in the{}
// then use '~' and "stat MyCustom"

UCLASS()
class ZEPPELIN_API AHexTilesManager : public ABaseTilesManager
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHexTilesManager();

	void Restart() override;

	// point with a good view on the whole map
	FVector GetViewpoint() const override;

	void GenerateMap(TileMap& tileMap) override;
	void LoadHexMap(TileMap& tileMap, const FString& mapName);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	TSubclassOf<AHexTile> MapTypeToTileType(char mapType) const;

	void PrepareMap(TileMap& tileMap);

protected:
	UPROPERTY(EditAnywhere, Category = "HexGrid|Layout")
	bool mIsOffsetNeededForTheFirstRow = true;

	UPROPERTY(EditAnywhere, Category = "HexGrid|MapProperty")
	float mWaterProbability;

	UPROPERTY(EditAnywhere, Category = "HexGrid")
	TMap<ETerrainType, TSubclassOf<AHexTile>> mHexTypes;

	Map _map;
	Map_settings _mapSettings;
};
