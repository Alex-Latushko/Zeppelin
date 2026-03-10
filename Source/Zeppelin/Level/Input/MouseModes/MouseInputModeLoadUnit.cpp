// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseModes/MouseInputModeLoadUnit.h"
#include "Tiles/BaseTile.h"
#include "Level/HexFrame.h"
#include "Level/LevelGameMode.h"
#include "Level/Units/BaseUnit.h"
#include "Components/TransportComponent.h"

UMouseInputModeLoadUnit::UMouseInputModeLoadUnit()
{
	mModeType = EMouseInputModeType::LoadUnit;
	mUnitsOnTile.Reset(3);
}

void UMouseInputModeLoadUnit::OnLeftButtonClicked()
{
	bool showActiveFrame = IsCurrentTileSuitable();

	if (!showActiveFrame) {
		return;
	}

	UTransportComponent* transportComponent = nullptr;
	mCurrentTile->GetAllUnitsOnTile(mUnitsOnTile);
	for (auto unit : mUnitsOnTile) {
		if (unit && unit->HasTransportComponent()) {
			transportComponent = unit->GetTransportComponent();
		}
	}

	if (!transportComponent) {
		return;
	}

	if (!mLevelGameMode) {
		return;
	}

	auto selectedUnit = mLevelGameMode->GetSelectedUnit();
	if (!selectedUnit) {
		return;
	}

	transportComponent->LoadUnit(selectedUnit);
	ReturnToDefaultMode();
}

void UMouseInputModeLoadUnit::OnRightButtonClicked()
{
	ReturnToDefaultMode();
}

bool UMouseInputModeLoadUnit::IsCurrentTileSuitable()
{
	if (mCurrentTile->IsTileEmpty()) {
		return false;
	}

	if (!mLevelGameMode) {
		return false;
	}

	auto selectedUnit = mLevelGameMode->GetSelectedUnit();
	if (!selectedUnit) {
		return false;
	}

	auto distance = mLevelGameMode->GetDistanceBetweenTiles(mCurrentTile, selectedUnit->GetCurrentTile());
	if (distance > 1) {
		return false;
	}

	UTransportComponent* transportComponent = nullptr;
	mCurrentTile->GetAllUnitsOnTile(mUnitsOnTile);
	for (auto unit : mUnitsOnTile) {
		if (unit && unit->HasTransportComponent()) {
			transportComponent = unit->GetTransportComponent();
		}
	}

	if (!transportComponent) {
		return false;
	}

	return transportComponent->CanLoadUnit(selectedUnit);
}
