// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseModes/BaseMouseInputMode.h"

#include "Level/Input/MouseInputModeManager.h"

void UBaseMouseInputMode::InitMode(UMouseInputModeManager* modeManager)
{
	mModeManager = modeManager;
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
