// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseModes/MouseInputModeDefault.h"

#include "Level/Input/MouseInputModeManager.h"
#include "Level/LevelGameMode.h"
#include "Level/HexFrame.h"
#include "Tiles/BaseTile.h"

UMouseInputModeDefault::UMouseInputModeDefault()
{
	mModeType = EMouseInputModeType::Default;
}

void UMouseInputModeDefault::OnLeftButtonClicked()
{
	ABaseTile* baseTile = GetTileUnderCursor();
	if (!baseTile) {
		return;
	}

	if (baseTile->IsTileEmpty()) {
		return;
	}

	if (!mLevelGameMode) {
		return;
	}

	mLevelGameMode->SelectTile(baseTile);
}

void UMouseInputModeDefault::OnRightButtonClicked()
{
	ABaseTile* tile = GetTileUnderCursor();
	if (!tile) {
		return;
	}

	if (!mLevelGameMode) {
		return;
	}

	mLevelGameMode->TryMoveToTile(tile);
}
