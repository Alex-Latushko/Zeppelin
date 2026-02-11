// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include <vector>
#include <queue>
#include <set>

#include "Level/TileMap.h"

class ABaseTile;
class ABazeZeppelinPawn;

/**
 * 
 */
class ZEPPELIN_API HexMapPathfinding
{
private:
	struct Tile {
		int32 tileId;
		int32 distanceFromStart;
		int32 distanceToAim;
		int32 totalDistance;
		int32 idOfParentTile = -1;
	};

	struct TilesTotalDistanceCompare
	{
		bool operator()(const Tile& lhs, const Tile& rhs) const
		{
			return lhs.totalDistance > rhs.totalDistance;
		}
	};

public:
	HexMapPathfinding(const TileMap& tileMap) : mTileMap(tileMap) {};

	void FindPath(const ABazeZeppelinPawn* fromPawn, const ABaseTile* toTile, std::vector<ABaseTile*>& path);
	void GetNeighboursIds(int32 tileId, std::array<int32, 6>& neighboursIds);
	// distance in the grid units
	int32 GetDistanceBetweenTiles(const ABaseTile* fromTile, const ABaseTile* toTile) const;

private:
	void ClearOldData(std::vector<ABaseTile*>& path);
	void ProcessTile(const ABazeZeppelinPawn* fromPawn, const ABaseTile* toTile, Tile& tileToProcess);
	void ConstructPath(const Tile& pawnTile, std::vector<ABaseTile*>& path);

	FIntVector OffsetToCubeCoordinates(const FIntPoint& hex) const;
	int32 HexDistance(const FIntPoint& a, const FIntPoint& b) const;

private:
	std::array<int32, 6> mNeighbours;
	std::priority_queue<Tile, std::vector<Tile>, TilesTotalDistanceCompare> mTilesToProcess;
	TMap<int32, int32> mBestDistanceFromStart;
	TSet<int32> mProcessedTilesId;
	TMap<int32, Tile> mProcessedTiles;
	const TileMap& mTileMap;

	// https://www.redblobgames.com/grids/hexagons/
	// odd-q grid
	typedef  std::array<FIntPoint, 6> NeighboursDifference;
	std::array<NeighboursDifference, 2> mNeighboursDifferences{ {
			// if the cell is in the odd rows 
			{{{+1, 0}, {-1, +1}, {0, -1},
			  {-1, 0}, {0, +1}, {+1, +1}}},

			  // if the cell is in the even rows 
			{{{ +1, 0 }, {0, -1}, {-1, -1},
			  {-1, 0},{+1, -1}, {0, +1}}}
	}};
};
