// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

#include "Zeppelin/BazeZeppelinPawn.h"
#include "Interfaces/SelectableInterface.h"
#include "Tiles/BaseTile.h"
#include "TilesManagers/HexTilesManager.h"
#include "UI/LevelUI.h"
#include "Utils/SaveUtils.hpp"


ALevelGameMode::ALevelGameMode()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	mPath.reserve(100);
}

void ALevelGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//DrawZeppelinNeighbours();

	if (mShouldDrawTilesIndexes) {
		DrawTilesIndexes();
	}
}

ALevelGameMode* ALevelGameMode::GetLevelGameMode(UWorld* world)
{
	if (!world) {
		return nullptr;
	}

	AGameModeBase* gameMode = UGameplayStatics::GetGameMode(world);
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

	if (zepellin->IsPawnMoving()) {
		return;
	}

	if (zepellin->GetMovementForTerrain(tile->GetTerrainType()) == 0) {
		return;
	}

	if (zepellin->GetCurrentTileId() == tile->GetId()) {
		return;
	}

	if (mMoveToTileParticles) {
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), mMoveToTileParticles, tile->GetActorLocation() + FVector(0, 0, 100), FRotator::ZeroRotator);
	}

	mPathfinding->FindPath(zepellin, tile, mPath);
	std::reverse(mPath.begin(), mPath.end());

	for (const auto& t : mPath) {
		zepellin->AddPointToMove({ t->GetActorLocation().X, t->GetActorLocation().Y }, t->GetId());
	}
}

const TileMap& ALevelGameMode::GetTileMap() const
{
	return mTileMap;
}

FVector ALevelGameMode::GetStartPositionForPlayer() const
{
	return mStartPositionForPlayer;
}

void ALevelGameMode::SaveMap() const
{
	SaveUtils::SaveHexMapToJSON(mTileMap.GetHeight(), mTileMap.GetWidth(), mTileMap.GetSimpeMap(), TEXT("SavedMap"));
}

void ALevelGameMode::LoadGame() {

	if (mZepellin && mZepellin->IsPawnMoving()) {
		return;
	}

	AHexTilesManager* hexTileManager = GetWorld()->SpawnActor<AHexTilesManager>(mHexTilesManagerType, FVector(0, 0, 0), FRotator::ZeroRotator);
	hexTileManager->LoadMap(mTileMap, TEXT("SavedMap"));

	mStartPositionForPlayer = hexTileManager->GetViewpoint();
}

void ALevelGameMode::BeginPlay()
{
	Super::BeginPlay();

	GenerateMap();
	mPathfinding = std::make_unique<HexMapPathfinding>(mTileMap);

	ABaseTile* tileToSpawnZeppelin = mTileMap.GetTile(3, 3);
	FVector locationToSpawnZeppelin = tileToSpawnZeppelin->GetActorLocation();
	mZepellin = GetWorld()->SpawnActor<ABazeZeppelinPawn>(mZepellinType, FVector(locationToSpawnZeppelin.X, locationToSpawnZeppelin.Y, 200), FRotator::ZeroRotator);
	mZepellin->SetCurrentTileId(tileToSpawnZeppelin->GetId());

	InitUI();
}

void ALevelGameMode::GenerateMap()
{
	AHexTilesManager* hexTileManager = GetWorld()->SpawnActor<AHexTilesManager>(mHexTilesManagerType, FVector(0, 0, 0), FRotator::ZeroRotator);
	hexTileManager->GenerateMap(mTileMap);

	mStartPositionForPlayer = hexTileManager->GetViewpoint();
}

void ALevelGameMode::InitUI()
{
	APlayerController* playerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!playerController) {
		return;
	}

	mLevelUIWidget = CreateWidget<ULevelUI>(playerController, mLevelUIWidgetClass);
	if (!mLevelUIWidget) {
		return;
	}
	mLevelUIWidget->AddToViewport();
}

void ALevelGameMode::DrawZeppelinNeighbours() const
{
	if (!mZepellin) {
		return;
	}

	std::array<int32, 6> mNeighbours;
	mPathfinding->GetNeighboursIds(mZepellin->GetCurrentTileId(), mNeighbours);

	for (auto neighbour : mNeighbours) {
		if (neighbour < 0) {
			continue;
		}

		auto tile = mTileMap.GetTileById(neighbour);
		UE_LOG(LogTemp, Display, TEXT("tile id: %d, index: {%d, %d}"), tile->GetId(), tile->GetIndexes().X, tile->GetIndexes().Y);
		DrawDebugSphere(GetWorld(), tile->GetActorLocation() + FVector(0, 0, 200), 20, 32, FColor::Yellow, false);
	}
}

void ALevelGameMode::ToggleDrawTilesIndexes()
{
	mShouldDrawTilesIndexes = !mShouldDrawTilesIndexes;
}

void ALevelGameMode::DrawTilesIndexes() const
{
	auto tileMap = mTileMap.GetMap();

	for (const auto& row : tileMap) {
		for (const auto& tile : row) {
			FString indexes = FString::Format(TEXT("{0}_{1}"), { tile->GetIndexes().X, tile->GetIndexes().Y });
			DrawDebugString(GetWorld(), FVector(0, -20, 50), indexes, tile, FColor::Cyan, 0.f);
		}
	}
}
