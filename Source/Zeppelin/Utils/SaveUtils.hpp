#pragma once

#include "CoreMinimal.h"
#include "../TilesManagers/SquareTilesManager.h"

namespace SaveUtils {
	void SaveMapToJSON(const TArray<TArray<CellTypes>>& map, const FString& fileName);
	bool LoadMapFromJson(TArray<TArray<CellTypes>>& map, const FString& fileName);
}
