// Fill out your copyright notice in the Description page of Project Settings.

#include "Level/HexMapPathfinding.h"

#include "Tiles/BaseTile.h"
#include "Zeppelin/BazeZeppelinPawn.h"

void HexMapPathfinding::FindPath(const ABazeZeppelinPawn* fromPawn, const ABaseTile* toTile, std::vector<ABaseTile*>& path)
{
	if (!fromPawn) {
		return;
	}

	if (!toTile) {
		return;
	}

	ClearOldData(path);

	Tile pawnTile;
	pawnTile.tileId = fromPawn->GetCurrentTileId();
	pawnTile.distanseFromStart = 0;
	pawnTile.distanseToAim = GetDistanceBetweenTiles(mTileMap.GetTileById(pawnTile.tileId), toTile);
	pawnTile.totalDistance = pawnTile.distanseFromStart + pawnTile.distanseToAim;
	pawnTile.idOfParentTile = -1;
	tilesToProcess.push(pawnTile);

	while (!tilesToProcess.empty()) {
		Tile tileToProcess = tilesToProcess.top();
		if (tileToProcess.tileId == toTile->GetId()) {
			break;
		}

		tilesToProcess.pop();
		ProcessTile(fromPawn, toTile, tileToProcess);
		processedTiles.insert(tileToProcess);
	}

	ConstructPath(pawnTile, path);
}

int32 HexMapPathfinding::GetDistanceBetweenTiles(const ABaseTile* fromTile, const ABaseTile* toTile) const
{
	if (!fromTile) {
		return 0;
	}

	if (!toTile) {
		return 0;
	}

	const FIntPoint fromIndexes = fromTile->GetIndexes();
	const FIntPoint toIndexes = toTile->GetIndexes();

	int32 xDistance = toIndexes.X - fromIndexes.X;
	int32 yDistance = toIndexes.Y - fromIndexes.Y;

	return FMath::FloorToInt(FMath::Sqrt(static_cast<float>(xDistance * xDistance + yDistance * yDistance)));
}

void HexMapPathfinding::ClearOldData(std::vector<ABaseTile*>& path)
{
	path.clear();
	while (!tilesToProcess.empty()) {
		tilesToProcess.pop();
	}
	processedTiles.clear();
}

void HexMapPathfinding::ProcessTile(const ABazeZeppelinPawn* fromPawn, const ABaseTile* toTile, Tile& tileToProcess)
{
	GetNeighboursIds(tileToProcess.tileId, mNeighbours);
	for (auto neighbourId : mNeighbours) {
		if (neighbourId < 0) {
			continue;
		}

		auto tileType = mTileMap.GetTileTypeById(neighbourId);
		if (fromPawn->GetMovementForTerrain(tileType) == 0) {
			continue;
		}

		auto checkId = [neighbourId](const Tile& tile) {return tile.tileId == neighbourId; };
		if (std::find_if(processedTiles.begin(), processedTiles.end(), checkId) != processedTiles.end()) {
			continue;
		}

		Tile newTileToProcess;
		newTileToProcess.tileId = neighbourId;
		newTileToProcess.distanseFromStart = tileToProcess.distanseFromStart + 1;
		newTileToProcess.distanseToAim = GetDistanceBetweenTiles(mTileMap.GetTileById(newTileToProcess.tileId), toTile);
		newTileToProcess.totalDistance = newTileToProcess.distanseFromStart + newTileToProcess.distanseToAim;
		newTileToProcess.idOfParentTile = tileToProcess.tileId;

		tilesToProcess.push(newTileToProcess);
	}
}

void HexMapPathfinding::ConstructPath(const Tile& pawnTile, std::vector<ABaseTile*>& path)
{
	if (tilesToProcess.empty()) {
		return;
	}

	Tile finalTile = tilesToProcess.top();
	if (finalTile.tileId < 0) {
		return;
	}

	path.push_back(mTileMap.GetTileById(finalTile.tileId));
	if (finalTile.idOfParentTile == pawnTile.tileId) {
		return;
	}

	int32 nextTileId = finalTile.idOfParentTile;
	while (true) {
		auto checkId = [nextTileId](const Tile& tile) {return tile.tileId == nextTileId; };
		auto nextTileIt = std::find_if(processedTiles.begin(), processedTiles.end(), checkId);
		if (nextTileIt == processedTiles.end()) {
			ensureMsgf(
				false,
				TEXT("Can't find next tile with id %d amoung processed tiles!"),
				nextTileId
			);
			continue;
		}

		ABaseTile* nextTile = mTileMap.GetTileById(nextTileIt->tileId);
		if (!nextTile) {
			ensureMsgf(
				false,
				TEXT("Can't get tile with id %d!"),
				nextTileIt->tileId
			);
			continue;
		}

		path.push_back(nextTile);

		if (nextTileIt->idOfParentTile == pawnTile.tileId) {
			break;
		}

		nextTileId = nextTileIt->idOfParentTile;
	}
}

void HexMapPathfinding::GetNeighboursIds(int32 tileId, std::array<int32, 6>& neighboursIds)
{
	for (auto& neighbour : neighboursIds) {
		neighbour = -1;
	}

	FIntPoint indexes = ABaseTile::GetIndexesById(tileId);
	bool isEvenRow = indexes.X & 1;
	NeighboursDifference neighboursDifference = mNeighboursDifferences[isEvenRow];

	for (size_t i = 0; i < neighboursDifference.size(); ++i) {
		FIntPoint neighbourIndexes = indexes + neighboursDifference[i];

		if (neighbourIndexes.X < 0 || neighbourIndexes.X >= mTileMap.GetHeight() ||
			neighbourIndexes.Y < 0 || neighbourIndexes.Y >= mTileMap.GetWidth())
		{
			continue;
		}

		neighboursIds[i] = ABaseTile::GetIdByIndexes(neighbourIndexes);
	}
}
