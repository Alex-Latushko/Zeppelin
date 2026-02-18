// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Units/BaseUnit.h"
#include "Components/PointLightComponent.h"

#include "Components/UnitMovementComponent.h"
#include "Tiles/BaseTile.h"


ABaseUnit::ABaseUnit() {
	pointLightComponent = CreateDefaultSubobject<UPointLightComponent>("SelectedMarker");
	pointLightComponent->SetupAttachment(bodyMesh);
	pointLightComponent->SetVisibility(false);

	mUnitMovementComponent = CreateDefaultSubobject<UUnitMovementComponent>("Movement");
}

void ABaseUnit::OnSelected()
{
	pointLightComponent->SetVisibility(true);
	UE_LOG(LogTemp, Display, TEXT("Unit selected: %s"), *GetName());
}

void ABaseUnit::OnDeselected()
{
	pointLightComponent->SetVisibility(false);
	UE_LOG(LogTemp, Display, TEXT("Unit deselected: %s"), *GetName());
}

void ABaseUnit::SetCurrentTile(ABaseTile* tile)
{
	auto currentTile = GetCurrentTile();
	if (currentTile) {
		currentTile->RemoveUnitFromTile(this);
	}
	tile->SetUnitForTile(this);

	AEntityOnMap::SetCurrentTile(tile);
}

void ABaseUnit::AddTileToMove(ABaseTile* tile)
{
	mUnitMovementComponent->AddTileToMove(tile);
}

int ABaseUnit::GetMovementForTerrain(ETerrainType terrainType) const
{
	return mUnitMovementComponent->GetMovementForTerrain(terrainType);
}

bool ABaseUnit::IsPawnMoving() const
{
	return mUnitMovementComponent->IsUnitMoving();
}
