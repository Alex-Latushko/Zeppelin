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
		int tileId;
		int distanseFromStart;
		int distanseToAim;
		int totalDistance;
		int idOfParentTile = -1;
	};

	struct TilesTotalDistanceCompare
	{
		bool operator()(const Tile& lhs, const Tile& rhs) const
		{
			return lhs.totalDistance > rhs.totalDistance;
		}
	};

	struct TilesIdCompare
	{
		bool operator()(const Tile& lhs, const Tile& rhs) const
		{
			return lhs.tileId > rhs.tileId;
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

private:
	std::array<int32, 6> mNeighbours;
	std::priority_queue<Tile, std::vector<Tile>, TilesTotalDistanceCompare> tilesToProcess;
	std::set<Tile, TilesIdCompare> processedTiles;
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
