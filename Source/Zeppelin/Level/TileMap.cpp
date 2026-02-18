// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/TileMap.h"

#include "Tiles/BaseTile.h"

TileMap::TileMap()
{
}

TileMap::~TileMap()
{
}

void TileMap::SetIsOffsetNeededForTheFirstRow(bool value)
{
	mIsOffsetNeededForTheFirstRow = value;
}

void TileMap::SetupSize(int32 height, int32 width)
{
	mHeight = height;
	mWidth = width;

	CleanMap();
	CleanSimpleMap();
}

int32 TileMap::GetHeight() const
{
	return mHeight;
}

int32 TileMap::GetWidth() const
{
	return mWidth;
}

void TileMap::SetTileMainSize(int32 value)
{
	mTileMainSize = value;
}

int32 TileMap::GetTileMainSize() const
{
	return mTileMainSize;
}

void TileMap::SetTile(int32 height, int32 width, ABaseTile* tile)
{
	if (!IsHeightAndWidthValid(height, width)) {
		return;
	}

	mMap[height][width] = tile;
	mSimpleMap[height * mWidth + width] = tile->GetTerrainType();
}

ETerrainType TileMap::GetTileTypeById(int32 id) const
{
	FIntPoint point = ABaseTile::GetIndexesById(id);
	return GetTileType(point.X, point.Y);
}

ETerrainType TileMap::GetTileType(int32 height, int32 width) const
{
	if (!IsHeightAndWidthValid(height, width)) {
		return ETerrainType::Invalid;
	}

	return mSimpleMap[height * mWidth + width];
}

ABaseTile* TileMap::GetTileById(int32 id) const
{
	FIntPoint point = ABaseTile::GetIndexesById(id);
	return GetTile(point.X, point.Y);
}

ABaseTile* TileMap::GetTile(int32 height, int32 width) const
{
	if (!IsHeightAndWidthValid(height, width)) {
		ensureMsgf(false, TEXT("Unvalid height or width coordinate: %d, %d!"), height, width);
		return nullptr;
	}
	return mMap[height][width];
}

const SimpleMap& TileMap::GetSimpeMap() const
{
	return mSimpleMap;
}

const TArray<TArray<ABaseTile*>>& TileMap::GetMap() const
{
	return mMap;
}

FVector TileMap::GetViewpoint() const
{
	FVector result;

	result.X = 85 * mWidth;
	result.Y = -50 * mWidth;
	result.Z = 70 * mWidth;

	return result;
}

void TileMap::CleanMap()
{
	for (const auto& row : mMap) {
		for (const auto& cell : row) {
			cell->Destroy();
		}
	}

	mMap.SetNumZeroed(mHeight);
	for (auto& column : mMap)
	{
		column.SetNumZeroed(mWidth);
	}
}

void TileMap::CleanSimpleMap()
{
	mSimpleMap.clear();
	mSimpleMap.reserve(mHeight * mWidth);
	mSimpleMap.insert(mSimpleMap.begin(), mHeight * mWidth, ETerrainType::Invalid);
}

bool TileMap::IsHeightAndWidthValid(int32 height, int32 width) const
{
	if ( (height < 0) || (height >= mHeight)) {
		return false;
	}

	if ((width < 0) || (width >= mWidth)) {
		return false;
	}

	return true;
}
