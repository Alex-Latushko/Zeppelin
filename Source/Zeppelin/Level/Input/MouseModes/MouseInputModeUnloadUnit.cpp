// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseModes/MouseInputModeUnloadUnit.h"
#include "Tiles/BaseTile.h"
#include "Level/HexFrame.h"
#include "Level/LevelGameMode.h"
#include "Level/Units/BaseUnit.h"
#include "Components/TransportComponent.h"


UMouseInputModeUnloadUnit::UMouseInputModeUnloadUnit()
{
	mModeType = EMouseInputModeType::UnloadUnit;
}

void UMouseInputModeUnloadUnit::OnLeftButtonClicked()
{
	if (!IsCurrentTileSuitable()) {
		return;
	}

	if (!mLevelGameMode) {
		return;
	}

	if (!mTransportComponent) {
		return;
	}

	mTransportComponent->UnloadUnit(mCurrentTile);
	ReturnToDefaultMode();
}

void UMouseInputModeUnloadUnit::OnRightButtonClicked()
{
	ReturnToDefaultMode();
}

void UMouseInputModeUnloadUnit::EnterMode(APlayerController* playerController)
{
	UBaseMouseInputMode::EnterMode(playerController);
	CheckTransportComponent();
}

bool UMouseInputModeUnloadUnit::IsCurrentTileSuitable()
{
	if (!mTransportComponent) {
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

	auto selectedUnitOnBoard = mTransportComponent->GetSelectedUnitOnBoard();
	if (!selectedUnitOnBoard) {
		return false;
	}

	return mCurrentTile->CanUnitEnterTile(selectedUnitOnBoard);
}

void UMouseInputModeUnloadUnit::CheckTransportComponent()
{
	if (!mLevelGameMode) {
		return;
	}

	auto selectedUnit = mLevelGameMode->GetSelectedUnit();
	if (!selectedUnit) {
		return;
	}

	mTransportComponent = selectedUnit->GetTransportComponent();
}
