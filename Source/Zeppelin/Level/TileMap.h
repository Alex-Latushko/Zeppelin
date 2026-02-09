// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include <vector>
#include "TilesManagers/TerrainType.h"

typedef std::vector<ETerrainType> SimpleMap;
class ABaseTile;

/**
 *
 */
class ZEPPELIN_API TileMap
{
public:
	TileMap();
	~TileMap();

	void SetIsOffsetNeededForTheFirstRow(bool value);

	void SetupSize(int32 height, int32 width);
	int32 GetHeight() const;
	int32 GetWidth() const;

	void SetTileMainSize(int32 value);
	int32 GetTileMainSize() const;

	void SetTile(int32 height, int32 width, ABaseTile* tile);

	ETerrainType GetTileTypeById(int32 id) const;
	ETerrainType GetTileType(int32 height, int32 width) const;
	ABaseTile* GetTileById(int32 id) const;
	ABaseTile* GetTile(int32 height, int32 width) const;

	const SimpleMap& GetSimpeMap() const;
	const TArray<TArray<ABaseTile*>>& GetMap() const;

	// point with a good view on the whole map
	FVector GetViewpoint() const;

protected:
	void CleanMap();
	void CleanSimpleMap();
	bool IsHeightAndWidthValid(int32 height, int32 width) const;

protected:
	bool mIsOffsetNeededForTheFirstRow;
	int32 mHeight;
	int32 mWidth;
	int32 mTileMainSize = 200;

	TArray<TArray<ABaseTile*>> mMap;
	SimpleMap mSimpleMap;
};
