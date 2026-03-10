// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseModes/BaseMouseInputMode.h"

#include "Level/Input/MouseInputModeManager.h"
#include "Level/Input/MouseInputModeDataAsset.h"
#include "Level/LevelGameMode.h"
#include "Tiles/BaseTile.h"
#include "Messages/MessageBus.h"
#include "Messages/Messages.h"

void UBaseMouseInputMode::OnTick(float deltaTime)
{
	ProcessHexFrame();
}

void UBaseMouseInputMode::InitMode(UMouseInputModeManager* modeManager, UMouseInputModeDataAsset* dataAsset)
{
	mModeManager = modeManager;

	mInactiveTileColor = dataAsset->InactiveTileColor;
	mActiveTileColor = dataAsset->ActiveTileColors[mModeType];
}

void UBaseMouseInputMode::EnterMode(APlayerController* playerController)
{
	mPlayerController = playerController;
	mLevelGameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	mHexFrame = mModeManager->GetBaseHexFrame();
	mHexFrame->SetColor(mActiveTileColor);
}

void UBaseMouseInputMode::ExitMode()
{
	mPlayerController = nullptr;
	mCurrentTile = nullptr;
	mHexFrame = nullptr;
}

ABaseTile* UBaseMouseInputMode::GetTileUnderCursor() const
{
	return mModeManager->GetTileUnderCursor();
}

void UBaseMouseInputMode::ProcessHexFrame()
{
	if (!mHexFrame) {
		return;
	}

	ABaseTile* baseTile = GetTileUnderCursor();
	if (!baseTile) {
		mHexFrame->SetActorHiddenInGame(true);
		mCurrentTile = nullptr;
		return;
	}

	if (mCurrentTile != baseTile) {
		mCurrentTile = baseTile;
		FVector frameLocation = mCurrentTile->GetActorLocation();
		frameLocation.X -= 5;
		frameLocation.Z = 20;

		mHexFrame->SetActorHiddenInGame(false);
		mHexFrame->SetActorLocation(frameLocation);
	}

	bool useActiveColor = IsCurrentTileSuitable();
	mHexFrame->SetColor(useActiveColor ? mActiveTileColor : mInactiveTileColor);
}

bool UBaseMouseInputMode::IsCurrentTileSuitable()
{
	return true;
}

void UBaseMouseInputMode::ReturnToDefaultMode() const
{
	FSetMouseInputMode msg;
	msg.newModeType = EMouseInputModeType::Default;
	UMessageBus::Broadcast(GetWorld(), msg);
}
