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

	auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	gameMode->SelectTile(baseTile);
}

void UMouseInputModeDefault::OnRightButtonClicked()
{
	ABaseTile* tile = GetTileUnderCursor();
	if (!tile) {
		return;
	}

	auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	gameMode->TryMoveToTile(tile);
}

void UMouseInputModeDefault::OnTick(float deltaTime)
{
	ProcessHexFrame();
}

void UMouseInputModeDefault::EnterMode(APlayerController* playerController)
{
	Super::EnterMode(playerController);

	mHexFrame = mModeManager->GetBaseHexFrame();
}

void UMouseInputModeDefault::ExitMode()
{
	Super::ExitMode();

	mCurrentTile = nullptr;
	mHexFrame = nullptr;
}

void UMouseInputModeDefault::ProcessHexFrame()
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

	if (mCurrentTile == baseTile) {
		return;
	}

	mCurrentTile = baseTile;
	FVector frameLocation = mCurrentTile->GetActorLocation();
	frameLocation.X -= 5;
	frameLocation.Z = 20;

	mHexFrame->SetActorHiddenInGame(false);
	mHexFrame->SetActorLocation(frameLocation);
}
