#pragma once

#include <vector>

#include "CoreMinimal.h"
#include "../TilesManagers/SquareTilesManager.h"
#include "TilesManagers/TerrainType.h"

namespace SaveUtils {
	void SaveMapToJSON(const TArray<TArray<CellTypes>>& map, const FString& fileName);
	bool LoadMapFromJson(TArray<TArray<CellTypes>>& map, const FString& fileName);

	void SaveHexMapToJSON(int32 height, int32 width, const std::vector<ETerrainType>& map, const FString& fileName);
	bool LoadHexMapFromJson(int32 height, int32 width, std::vector<ETerrainType>& map, const FString& fileName);
}
