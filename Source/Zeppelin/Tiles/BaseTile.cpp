// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseTile.h"
#include <Components/StaticMeshComponent.h>
#include <Components/SceneComponent.h>

#include "Level/EntityOnMap.h"
#include "Level/Units/BaseUnit.h"
#include "Level/Units/AirUnit.h"
#include "Level/Units/LandUnit.h"

FIntPoint ABaseTile::GetIndexesById(int id)
{
	FIntPoint result;
	result.X = id / 1000;
	result.Y = id - result.X * 1000;

	return result;
}

int32 ABaseTile::GetIdByIndexes(FIntPoint indexes)
{
	return indexes.X * 1000 + indexes.Y;
}

// Sets default values
ABaseTile::ABaseTile()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	mMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TileMesh"));

	mMesh->SetupAttachment(RootComponent);

}

void ABaseTile::SetIndexes(int x, int y)
{
	mIndexes.X = x;
	mIndexes.Y = y;
	mId = GetIdByIndexes(mIndexes);
}

FIntPoint ABaseTile::GetIndexes() const
{
	return mIndexes;
}

int ABaseTile::GetId() const
{
	return mId;
}

ETerrainType ABaseTile::GetTerrainType() const
{
	return mTerrainType;
}

void ABaseTile::OnSelected()
{
}

bool ABaseTile::IsTileEmpty() const
{
	return !(mAirUnit || mLandUnit);
}

AEntityOnMap* ABaseTile::GetEntityOnTile() const
{
	if (mAirUnit) {
		return Cast<AEntityOnMap>(mAirUnit);
	}

	return Cast<AEntityOnMap>(mLandUnit);
}

void ABaseTile::GetAllUnitsOnTile(TArray<ABaseUnit*>& units)
{
	units.Reset();
	units.Add(mAirUnit);
	units.Add(mLandUnit);
}

bool ABaseTile::CanUnitEnterTile(const ABaseUnit* newUnit)
{
	const int32 movementCost = newUnit->GetMovementForTerrain(GetTerrainType());
	if (movementCost == 0) {
		return false;
	}

	return HasSpaceForUnit(newUnit);
}

bool ABaseTile::HasSpaceForUnit(const ABaseUnit* newUnit)
{
	const auto domainType = newUnit->GetEntityDomain();
	switch (domainType) {
	case EEntityDomain::Air: {
		return mAirUnit == nullptr;
	}
	case EEntityDomain::Land: {
		return mLandUnit == nullptr;
	}
	}
	return false;
}

void ABaseTile::SetUnitForTile(ABaseUnit* newUnit)
{
	const auto domainType = newUnit->GetEntityDomain();
	switch (domainType) {
		case EEntityDomain::Air: {
			mAirUnit = Cast<AAirUnit>(newUnit);
			break;
		}
		case EEntityDomain::Land: {
			mLandUnit = Cast<ALandUnit>(newUnit);
			break;
		}
	}
}

void ABaseTile::RemoveUnitFromTile(ABaseUnit* newUnit)
{
	const auto domainType = newUnit->GetEntityDomain();
	switch (domainType) {
		case EEntityDomain::Air: {
			mAirUnit = nullptr;
			break;
		}
		case EEntityDomain::Land: {
			mLandUnit = nullptr;
			break;
		}
	}
}
