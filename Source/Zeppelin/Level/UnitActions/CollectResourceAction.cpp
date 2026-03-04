// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/UnitActions/CollectResourceAction.h"

#include "Level/Units/BaseUnit.h"
#include "Level/ResourceType.h"
#include "TilesManagers/TerrainType.h"
#include "Tiles/BaseTile.h"
#include "Level/LevelInventory.h"

void UCollectResourceAction::Execute()
{
	if (!mOwner) {
		ensureMsgf(false, TEXT("Action must be initialized before execute : no owner!"));
		return;
	}

	if (!mOwner->HasActionPoints(1)) {
		return;
	}

	const auto* tile = mOwner->GetCurrentTile();
	if (!tile) {
		return;
	}

	const auto terrainType = tile->GetTerrainType();

	auto* levelInventory = GetWorld()->GetSubsystem<ULevelInventory>();
	if (!levelInventory) {
		return;
	}

	levelInventory->AddResource(GetResourceByTerrainType(terrainType), GetAmountToCollect());
	mOwner->ResetAllActionPoints();
}

EResourceType UCollectResourceAction::GetResourceByTerrainType(ETerrainType terrainType) const
{
	switch (terrainType) {
	case ETerrainType::Water: {
		return EResourceType::Food;
	}
	case ETerrainType::Grassland: {
		return EResourceType::Food;
	}
	case ETerrainType::Forest: {
		return EResourceType::Wood;
	}
	case ETerrainType::Desert: {
		return EResourceType::Spice;
	}
	case ETerrainType::Mountain: {
		return EResourceType::Metal;
	}
	default:
		ensureMsgf(false, TEXT("This terrain type don't have resource!"));
		return EResourceType::Food;
	}
}

int32 UCollectResourceAction::GetAmountToCollect() const
{
	return mBaseAmountToCollect;
}
