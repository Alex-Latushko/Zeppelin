// Fill out your copyright notice in the Description page of Project Settings.

#include "Level/HexMapPathfinding.h"

#include "Tiles/BaseTile.h"
#include "Level/Units/BaseUnit.h"

void HexMapPathfinding::FindPath(const ABaseUnit* fromPawn, const ABaseTile* toTile, std::vector<ABaseTile*>& path)
{
	if (!fromPawn) {
		return;
	}

	if (!toTile) {
		return;
	}

	ClearOldData(path);

	Tile pawnTile;
	pawnTile.tileId = fromPawn->GetCurrentTile()->GetId();
	pawnTile.distanceFromStart = 0;
	pawnTile.distanceToAim = GetDistanceBetweenTiles(mTileMap.GetTileById(pawnTile.tileId), toTile);
	pawnTile.totalDistance = pawnTile.distanceFromStart + pawnTile.distanceToAim;
	pawnTile.idOfParentTile = -1;
	mTilesToProcess.push(pawnTile);

	while (!mTilesToProcess.empty()) {
		Tile tileToProcess = mTilesToProcess.top();

		if ((mBestDistanceFromStart.Contains(tileToProcess.tileId)) && (mBestDistanceFromStart[tileToProcess.tileId] != tileToProcess.distanceFromStart)) {
			mTilesToProcess.pop();
			continue;
		}

		if (tileToProcess.tileId == toTile->GetId()) {
			break;
		}

		mTilesToProcess.pop();

		ProcessTile(fromPawn, toTile, tileToProcess);
		mProcessedTilesId.Add(tileToProcess.tileId);
		mProcessedTiles.Add(tileToProcess.tileId, tileToProcess);
	}

	ConstructPath(pawnTile, path);
}

int32 HexMapPathfinding::GetDistanceBetweenTiles(const ABaseTile* fromTile, const ABaseTile* toTile) const
{
	if (!fromTile) {
		return -1;
	}

	if (!toTile) {
		return -1;
	}

	const FIntPoint fromIndexes = fromTile->GetIndexes();
	const FIntPoint toIndexes = toTile->GetIndexes();

	return HexDistance(fromIndexes, toIndexes);
}

int32 HexMapPathfinding::HexDistance(const FIntPoint& a, const FIntPoint& b) const
{
	FIntVector ac = OffsetToCubeCoordinates(a);
	FIntVector bc = OffsetToCubeCoordinates(b);

	return FMath::Max3(
		FMath::Abs(ac.X - bc.X),
		FMath::Abs(ac.Y - bc.Y),
		FMath::Abs(ac.Z - bc.Z)
	);
}

FIntVector HexMapPathfinding::OffsetToCubeCoordinates(const FIntPoint& hex) const
{
	// even-q ,x for coloms
	bool parity = hex.X & 1;
	int32 x = hex.X;
	int32 y = hex.Y - (hex.X + parity) / 2;
	int32 z = -x - y;
	return FIntVector(x, y, z);
}

void HexMapPathfinding::ClearOldData(std::vector<ABaseTile*>& path)
{
	path.clear();
	while (!mTilesToProcess.empty()) {
		mTilesToProcess.pop();
	}
	mProcessedTiles.Reset();
	mProcessedTilesId.Reset();
	mBestDistanceFromStart.Reset();
}

void HexMapPathfinding::ProcessTile(const ABaseUnit* fromPawn, const ABaseTile* toTile, Tile& tileToProcess)
{
	GetNeighboursIds(tileToProcess.tileId, mNeighbours);
	for (auto neighbourId : mNeighbours) {
		if (neighbourId < 0) {
			continue;
		}

		auto neighbourTile = mTileMap.GetTileById(neighbourId);
		if (!neighbourTile->HasSpaceForUnit(fromPawn)) {
			continue;
		}

		const int32 movementCost = fromPawn->GetMovementForTerrain(neighbourTile->GetTerrainType());
		if (movementCost == 0) {
			continue;
		}

		if (mProcessedTilesId.Contains(neighbourId)) {
			continue;
		}

		Tile newTileToProcess;
		newTileToProcess.tileId = neighbourId;
		newTileToProcess.distanceFromStart = tileToProcess.distanceFromStart + movementCost;
		newTileToProcess.distanceToAim = GetDistanceBetweenTiles(mTileMap.GetTileById(newTileToProcess.tileId), toTile);
		newTileToProcess.totalDistance = newTileToProcess.distanceFromStart + newTileToProcess.distanceToAim;
		newTileToProcess.idOfParentTile = tileToProcess.tileId;

		if ((mBestDistanceFromStart.Contains(neighbourId)) && (mBestDistanceFromStart[neighbourId] <= newTileToProcess.distanceFromStart)) {
			continue;
		}
		mBestDistanceFromStart.Add(neighbourId, newTileToProcess.distanceFromStart);

		mTilesToProcess.push(newTileToProcess);
	}
}

void HexMapPathfinding::ConstructPath(const Tile& pawnTile, std::vector<ABaseTile*>& path)
{
	if (mTilesToProcess.empty()) {
		return;
	}

	Tile finalTile = mTilesToProcess.top();
	if (finalTile.tileId < 0) {
		return;
	}

	path.push_back(mTileMap.GetTileById(finalTile.tileId));
	if (finalTile.idOfParentTile == pawnTile.tileId) {
		return;
	}

	int32 nextTileId = finalTile.idOfParentTile;
	while (true) {
		if (!mProcessedTiles.Contains(nextTileId)) {
			ensureMsgf(
				false,
				TEXT("Can't find next tile with id %d amoung processed tiles!"),
				nextTileId
			);
			break;
		}
		const Tile nextTile = mProcessedTiles[nextTileId];

		ABaseTile* nextTileActor = mTileMap.GetTileById(nextTileId);
		if (!nextTileActor) {
			ensureMsgf(
				false,
				TEXT("Can't get tile with id %d!"),
				nextTile.tileId
			);
			break;
		}

		path.push_back(nextTileActor);

		if (nextTile.idOfParentTile == pawnTile.tileId) {
			break;
		}

		nextTileId = nextTile.idOfParentTile;
	}
}

void HexMapPathfinding::GetNeighboursIds(int32 tileId, std::array<int32, 6>& neighboursIds)
{
	for (auto& neighbour : neighboursIds) {
		neighbour = -1;
	}

	FIntPoint indexes = ABaseTile::GetIndexesById(tileId);
	bool isOddRow = indexes.X & 1;
	NeighboursDifference neighboursDifference = mNeighboursDifferences[isOddRow];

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
