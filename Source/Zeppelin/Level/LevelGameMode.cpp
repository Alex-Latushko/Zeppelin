// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelGameMode.h"

#include "Kismet/GameplayStatics.h"

#include "Zeppelin/BazeZeppelinPawn.h"
#include "Interfaces/SelectableInterface.h"
#include "Tiles/BaseTile.h"
#include "TilesManagers/HexTilesManager.h"

ALevelGameMode* ALevelGameMode::GetGameModeForActor(AActor* actor)
{
	if (!actor) {
		return nullptr;
	}

	AGameModeBase* gameMode = UGameplayStatics::GetGameMode(actor->GetWorld());
	if (!gameMode) {
		return nullptr;
	}

	ALevelGameMode* levelGameMode = Cast<ALevelGameMode>(gameMode);

	return levelGameMode;
}

void ALevelGameMode::SetSelectedObject(ISelectableInterface* newObject)
{

	if (newObject == mSelectedObject) {
		return;
	}

	if (mSelectedObject) {
		mSelectedObject->OnDeselected();
	}

	mSelectedObject = newObject;

	if (mSelectedObject) {
		mSelectedObject->OnSelected();
	}
}

ISelectableInterface* ALevelGameMode::GetSelectedObject() const
{
	return mSelectedObject;
}

void ALevelGameMode::TryMoveToTile(ABaseTile* tile)
{
	if (!tile) {
		return;
	}
	
	if (!mSelectedObject) {
		return;
	}

	ABazeZeppelinPawn* zepellin = Cast<ABazeZeppelinPawn>(mSelectedObject);
	if (!zepellin) {
		return;
	}

	zepellin->AddPointToMove({tile->GetActorLocation().X, tile->GetActorLocation().Y}, tile->GetId());
}

const TileMap& ALevelGameMode::GetTileMap() const
{
	return mTileMap;
}

void ALevelGameMode::BeginPlay()
{
	Super::BeginPlay();

	AActor* actor = UGameplayStatics::GetActorOfClass(GetWorld(), ABazeZeppelinPawn::StaticClass());
	mZepellin = Cast<ABazeZeppelinPawn>(actor);
	if (!mZepellin) {
		//TODO Error!
	}

	GenerateMap();
}

void ALevelGameMode::GenerateMap()
{
	AHexTilesManager* hexTileManager = GetWorld()->SpawnActor<AHexTilesManager>(mHexTilesManagerType, FVector(0, 0, 0), FRotator::ZeroRotator);
	hexTileManager->GenerateMap(mTileMap);
}
