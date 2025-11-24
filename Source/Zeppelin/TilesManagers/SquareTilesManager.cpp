// Fill out your copyright notice in the Description page of Project Settings.


#include "SquareTilesManager.h"

#include "../Utils/SaveUtils.hpp"

// Sets default values
ASquareTilesManager::ASquareTilesManager()
{

}

// Called when the game starts or when spawned
void ASquareTilesManager::BeginPlay()
{
	Super::BeginPlay();

	if (!mEnable) {
		return;
	}

	CreateInitialMap();
}

void ASquareTilesManager::CreateInitialMap() {
	PrepareAutomotonMaps();

	DrawMap();
}

void ASquareTilesManager::DrawMap() {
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

	float horizontalStep = mTileMainSize;
	float verticalStep = mTileMainSize;
	TSubclassOf<ASquareTile> tileTypeToSpawn;
	for (int32 h = 0; h < mGridHeight; ++h) {
		const float hPos = h * verticalStep;
		for (int32 w = 0; w < mGridWidth; ++w) {
			tileTypeToSpawn = CellTypeToTileType(mainMap[h][w]);
			const float wPos = w * horizontalStep;
			ASquareTile* tileToSpawn = GetWorld()->SpawnActor<ASquareTile>(tileTypeToSpawn, FVector(wPos, hPos, 0), FRotator::ZeroRotator);
			tileToSpawn->mIndexes = FIntPoint{ h, w };

			mTiles[h][w] = tileToSpawn;
		}
	}
}

void ASquareTilesManager::Restart() {

	//print_map(_map);

	if (!mEnable) {
		return;
	}

	int32 numberOfSteps = 1;
	if (mApplyAllSteps) {
		numberOfSteps = mNumberOfSteps;
	}

	for (auto i = 0; i < numberOfSteps; ++i) {
		ProcessOneStepForAutomoton();
	}

	if (mApplyAllSteps) {
		AddShallowWater();
	}

	DrawMap();
}

FVector ASquareTilesManager::GetViewpoint() const
{
	return  FVector{95, -60, 90} * mGridWidth;
}

TSubclassOf<ASquareTile> ASquareTilesManager::CellTypeToTileType(CellTypes cellType) const {
	switch (cellType) {
	case CellTypes::Land: return mGrasslandTileType;
		break;
	case CellTypes::DeepWater: return mWaterTileType;
		break;
	case CellTypes::ShallowWater: return mShallowWaterTileType;
		break;
	default: return mWaterTileType;
		break;
	}
}

int32 ASquareTilesManager::CountNeighborsOfType(const TArray<TArray<CellTypes>>& map, int32 w, int32 h, CellTypes type, bool boundaryType) {
	int32 count = 0;

	for (int32 OffsetW = -1; OffsetW <= 1; ++OffsetW)
	{
		for (int32 OffsetH = -1; OffsetH <= 1; ++OffsetH)
		{
			// Skip the cell itself
			if (OffsetW == 0 && OffsetH == 0)
				continue;

			int32 NeighborW = w + OffsetW;
			int32 NeighborH = h + OffsetH;

			// Out of bounds counts as water
			if (NeighborW < 0 || NeighborW >= mGridWidth ||
				NeighborH < 0 || NeighborH >= mGridHeight)
			{
				if (boundaryType) {
					++count;
				}
				
			}
			else if (map[NeighborH][NeighborW] == type)
			{
				++count;
			}
		}
	}

	return count;
}

void ASquareTilesManager::CopyAuxMapToMainMap() {
	for (int32 h = 0; h < mGridHeight; ++h)
	{
		for (int32 w = 0; w < mGridWidth; ++w)
		{
			mainMap[h][w] = auxMap[h][w];
		}
	}
}

void ASquareTilesManager::PrepareAutomotonMaps() {
	mainMap.SetNumZeroed(mGridHeight);
	for (auto& column : mainMap)
	{
		column.SetNumZeroed(mGridWidth);
	}

	auxMap.SetNumZeroed(mGridHeight);
	for (auto& column : auxMap)
	{
		column.SetNumZeroed(mGridWidth);
	}

	for (int32 h = 0; h < mGridHeight; ++h) {
		for (int32 w = 0; w < mGridWidth; ++w) {
			auxMap[h][w] = CellTypes::Land;

			float value = FMath::FRand();
			if (value < mWaterProbability) {
				auxMap[h][w] = CellTypes::DeepWater;
			}
			mainMap[h][w] = auxMap[h][w];
		}
	}
}

void ASquareTilesManager::ProcessOneStepForAutomoton() {
	//OneStepSimpleRule();
	OneStepDayNightRule();
	CopyAuxMapToMainMap();
}

void ASquareTilesManager::OneStepDayNightRule() {
	for (int32 h = 0; h < mGridHeight; ++h) {
		for (int32 w = 0; w < mGridWidth; ++w) {
			auxMap[h][w] = CellTypes::Land;
			if (mainMap[h][w] == CellTypes::DeepWater) { // water
				const auto neighbours = CountNeighborsOfType(mainMap, w, h, CellTypes::DeepWater, true);
				if ((neighbours == 3) ||
					(neighbours == 4) ||
					(neighbours == 6) ||
					(neighbours == 7) ||
					(neighbours == 8)) {
					auxMap[h][w] = CellTypes::DeepWater;
				}
			}
			else { // ground
				const auto neighbours = CountNeighborsOfType(mainMap, w, h, CellTypes::DeepWater, true);
				if ((neighbours == 3) ||
					(neighbours == 6) ||
					(neighbours == 7) ||
					(neighbours == 8)) {
					auxMap[h][w] = CellTypes::DeepWater;
				}
			}
		}
	}
}

void ASquareTilesManager::OneStepSimpleRule() {
	for (int32 h = 0; h < mGridHeight; ++h) {
		for (int32 w = 0; w < mGridWidth; ++w) {
			auxMap[h][w] = CellTypes::Land;
			if (mainMap[h][w] == CellTypes::DeepWater) { // water
				if (CountNeighborsOfType(mainMap, w, h, CellTypes::DeepWater, true) >= mValueToTransform) {
					auxMap[h][w] = CellTypes::DeepWater;
				}
			}
			else { // ground
				if (CountNeighborsOfType(mainMap, w, h, CellTypes::DeepWater, true) > mValueToTransform) {
					auxMap[h][w] = CellTypes::DeepWater;
				}
			}
		}
	}
}

void ASquareTilesManager::AddShallowWater() {
	for (int32 h = 0; h < mGridHeight; ++h) {
		for (int32 w = 0; w < mGridWidth; ++w) {

			if (mainMap[h][w] == CellTypes::DeepWater) { // water
				if (CountNeighborsOfType(mainMap, w, h, CellTypes::Land) > 0) {
					auxMap[h][w] = CellTypes::ShallowWater;
				}
			}
		}
	}
	CopyAuxMapToMainMap();

	for (auto n = 0; n < 2; ++n) {
		for (int32 h = 0; h < mGridHeight; ++h) {
			for (int32 w = 0; w < mGridWidth; ++w) {

				if (mainMap[h][w] == CellTypes::DeepWater) { // water
					if (CountNeighborsOfType(mainMap, w, h, CellTypes::ShallowWater)> 0) {
						float value = FMath::FRand();
						if (value < 0.10f) {
							auxMap[h][w] = CellTypes::ShallowWater;
						}
					}
				}
			}
		}
		CopyAuxMapToMainMap();
	}
}

void ASquareTilesManager::SaveMap() const {
	SaveUtils::SaveMapToJSON(mainMap, "Map_01");
}

void ASquareTilesManager::LoadMap() {
	SaveUtils::LoadMapFromJson(mainMap, "Map_01");
	DrawMap();
}
