// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseModes/BaseMouseInputMode.h"

#include "Level/Input/MouseInputModeManager.h"
#include "Level/Input/MouseInputModeDataAsset.h"

void UBaseMouseInputMode::InitMode(UMouseInputModeManager* modeManager, UMouseInputModeDataAsset* dataAsset)
{
	mModeManager = modeManager;

	mInactiveTileColor = dataAsset->InactiveTileColor;
	mActiveTileColor = dataAsset->ActiveTileColors[mModeType];
}

void UBaseMouseInputMode::EnterMode(APlayerController* playerController)
{
	mPlayerController = playerController;
}

void UBaseMouseInputMode::ExitMode()
{
	mPlayerController = nullptr;
}

ABaseTile* UBaseMouseInputMode::GetTileUnderCursor() const
{
	return mModeManager->GetTileUnderCursor();
}
