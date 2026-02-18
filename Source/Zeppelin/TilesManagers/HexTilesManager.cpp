// Fill out your copyright notice in the Description page of Project Settings.


#include "HexTilesManager.h"
#include "Level/TileMap.h"
#include "Utils/SaveUtils.hpp"

// Sets default values
AHexTilesManager::AHexTilesManager()
{

}

// Called when the game starts or when spawned
void AHexTilesManager::BeginPlay()
{
	Super::BeginPlay();

	// _mapSettings.set_width(mGridWidth); // amount of elements in the inner vector
	// _mapSettings.set_height(mGridHeight); //amount of vectors

	//Restart();
}

void AHexTilesManager::Restart() {

}

FVector AHexTilesManager::GetViewpoint() const{
	FVector result;

	result.X = 10 * mGridWidth;
	result.Y = 60 * mGridWidth;
	result.Z = 12 * mGridWidth;

	return result;
}

void AHexTilesManager::GenerateMap(TileMap& tileMap)
{
	if (!mEnable) {
		return;
	}

	_mapSettings.set_width(mGridWidth); // amount of elements in the inner vector
	_mapSettings.set_height(mGridHeight); //amount of vectors

	map_reset(_map, &_mapSettings);
	map_gen(_map, &_mapSettings);

	//print_map(_map);

	for (const auto& row : mTiles) {
		for (const auto& cell : row) {
			cell->Destroy();
		}
	}

	mTiles.SetNumZeroed(mGridHeight);
	for (auto& column : mTiles)
	{
		column.SetNumZeroed(mGridWidth);
	}

	PrepareMap(tileMap);

	float horizontalStep = 0.5 * mTileMainSize * sqrt(3);;
	float verticalStep = 0.75 * mTileMainSize;

	int isNeedOffset = mIsOffsetNeededForTheFirstRow ? 1 : 0;
	float rowOffset = 0.5 * horizontalStep;

	for (int32 h = 0; h < mGridHeight; ++h)
	{
		const float hPos = h * verticalStep;

		for (int32 w = 0; w < mGridWidth; ++w)
		{
			TSubclassOf<AHexTile> tileTypeToSpawn = MapTypeToTileType(_map[h][w]->get_type());

			const float wPos = rowOffset * isNeedOffset + w * horizontalStep;
			ABaseTile* tileToSpawn = GetWorld()->SpawnActor<AHexTile>(tileTypeToSpawn, FVector(wPos, hPos, 0), FRotator::ZeroRotator);
			tileToSpawn->SetIndexes(h, w);

			mTiles[h][w] = tileToSpawn;
			tileMap.SetTile(h, w, tileToSpawn);

#if WITH_EDITOR
			if (tileToSpawn)
			{
				tileToSpawn->SetActorLabel(FString::Printf(TEXT("Hex_%d_%d"), h, w));
				tileToSpawn->AttachToActor(
					this,
					FAttachmentTransformRules::KeepWorldTransform
				);
			}
#endif
		}

		isNeedOffset = !static_cast<bool>(isNeedOffset);
	}
}

void AHexTilesManager::LoadHexMap(TileMap& tileMap, const FString& mapName)
{
	SimpleMap simpleMap;
	if (!SaveUtils::LoadHexMapFromJson(mGridHeight, mGridWidth, simpleMap, mapName)) {
		return;
	}

	mTiles.SetNumZeroed(mGridHeight);
	for (auto& column : mTiles)
	{
		column.SetNumZeroed(mGridWidth);
	}

	tileMap.SetupSize(mGridHeight, mGridWidth);

	float horizontalStep = 0.5 * mTileMainSize * sqrt(3);;
	float verticalStep = 0.75 * mTileMainSize;

	int isNeedOffset = mIsOffsetNeededForTheFirstRow ? 1 : 0;
	float rowOffset = 0.5 * horizontalStep;

	for (int32 h = 0; h < mGridHeight; ++h)
	{
		const float hPos = h * verticalStep;

		for (int32 w = 0; w < mGridWidth; ++w)
		{
			TSubclassOf<AHexTile> tileTypeToSpawn = mHexTypes[simpleMap[h * mGridWidth + w]];

			const float wPos = rowOffset * isNeedOffset + w * horizontalStep;
			ABaseTile* tileToSpawn = GetWorld()->SpawnActor<AHexTile>(tileTypeToSpawn, FVector(wPos, hPos, 0), FRotator::ZeroRotator);
			tileToSpawn->SetIndexes(h, w);
			tileMap.SetTile(h, w, tileToSpawn);

#if WITH_EDITOR
			if (tileToSpawn)
			{
				tileToSpawn->SetActorLabel(FString::Printf(TEXT("Hex_%d_%d"), h, w));
				tileToSpawn->AttachToActor(
					this,
					FAttachmentTransformRules::KeepWorldTransform
				);
			}
#endif
		}

		isNeedOffset = !static_cast<bool>(isNeedOffset);
	}
}

TSubclassOf<AHexTile> AHexTilesManager::MapTypeToTileType(char mapType) const {
	switch (mapType) {
	case SimpleTileTypes::Grassland: return mHexTypes[ETerrainType::Grassland];
		break;
	case SimpleTileTypes::Desert: return mHexTypes[ETerrainType::Desert];
		break;
	case SimpleTileTypes::Forest: return mHexTypes[ETerrainType::Forest];
		break;
	case SimpleTileTypes::Mountain: return mHexTypes[ETerrainType::Mountain];
		break;
	case SimpleTileTypes::Swamp: return mHexTypes[ETerrainType::Swamp];
		break;
	default: return mHexTypes[ETerrainType::Water];
		break;
	}
}

void AHexTilesManager::PrepareMap(TileMap& tileMap)
{
	tileMap.SetupSize(mGridHeight, mGridWidth);
	tileMap.SetTileMainSize(mTileMainSize);
}


