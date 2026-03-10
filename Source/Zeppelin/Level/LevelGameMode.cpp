// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"

#include "Level/EntityOnMap.h"
#include "Level/Units/BaseUnit.h"
#include "Level/TurnManager.h"
#include "Interfaces/SelectableInterface.h"
#include "Tiles/BaseTile.h"
#include "TilesManagers/HexTilesManager.h"
#include "Messages/MessageBus.h"
#include "Messages/Messages.h"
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

void ALevelGameMode::SelectTile(ABaseTile* tile)
{
	SetSelectedEntity(tile->GetEntityOnTile());
}

void ALevelGameMode::SetSelectedEntity(AEntityOnMap* newEntity)
{
	if (newEntity == mSelectedEntity) {
		return;
	}

	if (mSelectedEntity) {
		mSelectedEntity->OnDeselected();
	}

	mSelectedEntity = newEntity;

	if (mSelectedEntity) {
		mSelectedEntity->OnSelected();
	}

	UpdateUIForSelectedEntity();
}

AEntityOnMap* ALevelGameMode::GetSelectedEntity() const
{
	return mSelectedEntity;
}

ABaseUnit* ALevelGameMode::GetSelectedUnit() const
{
	return Cast<ABaseUnit>(GetSelectedEntity());
}

void ALevelGameMode::TryMoveToTile(ABaseTile* tile)
{
	if (!tile) {
		return;
	}
	
	if (!mSelectedEntity) {
		return;
	}

	ABaseUnit* unit = Cast<ABaseUnit>(mSelectedEntity);
	if (!unit) {
		return;
	}

	if (unit->IsPawnMoving()) {
		return;
	}

	if (unit->GetMovementForTerrain(tile->GetTerrainType()) == 0) {
		return;
	}

	if (unit->GetCurrentTile() == tile) {
		return;
	}

	if (mMoveToTileParticles) {
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), mMoveToTileParticles, tile->GetActorLocation() + FVector(0, 0, 100), FRotator::ZeroRotator);
	}

	mPathfinding->FindPath(unit, tile, mPath);
	std::reverse(mPath.begin(), mPath.end());

	unit->CleanMovePath();
	for (const auto& oneTile : mPath) {
		unit->AddTileToMove(oneTile);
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

	for (const auto unit : mUnits) {
		if (unit && unit->IsPawnMoving()) {
			return;
		}
	}

	AHexTilesManager* hexTileManager = GetWorld()->SpawnActor<AHexTilesManager>(mHexTilesManagerType, FVector(0, 0, 0), FRotator::ZeroRotator);
	hexTileManager->LoadHexMap(mTileMap, TEXT("SavedMap"));

	mStartPositionForPlayer = hexTileManager->GetViewpoint();

	FMapLoaded message;
	UMessageBus::Broadcast(GetWorld(), message);
}

void ALevelGameMode::GetNeighbourTilesId(int32 tileId, std::array<int32, 6>& neighboursIds)
{
	if (mPathfinding) {
		mPathfinding->GetNeighboursIds(tileId, neighboursIds);
	}
}

int32 ALevelGameMode::GetDistanceBetweenTiles(const ABaseTile* fromTile, const ABaseTile* toTile) const
{
	if (mPathfinding) {
		return mPathfinding->GetDistanceBetweenTiles(fromTile, toTile);
	}

	return -1;
}

void ALevelGameMode::BeginPlay()
{
	Super::BeginPlay();

	GenerateMap();
	mPathfinding = std::make_unique<HexMapPathfinding>(mTileMap);

	SpawnUnit(mZepellinType, 3, 3);
	SpawnUnit(mTestLandUnit, 4, 4);
	SpawnUnit(mTestLandUnit, 4, 3);

	InitUI();
	InitTurnManager();

	InitSubcriptions();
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

void ALevelGameMode::InitTurnManager()
{
	auto turnManager = GetWorld()->GetSubsystem<UTurnManager>();
	if (!turnManager) {
		return;
	}

	turnManager->Start();
}

void ALevelGameMode::InitSubcriptions()
{
	UMessageBus::SubscribeWeakLambda<FUnitActionPointChanged>(this, [this](const FUnitActionPointChanged& message) {
			if (message.mUnit == mSelectedEntity) {
				UpdateUIForSelectedEntity();
			}
		});
}

void ALevelGameMode::SpawnUnit(TSubclassOf<ABaseUnit> unitClass, int tileHeight, int tileWidth)
{
	ABaseTile* tileToSpawn = mTileMap.GetTile(tileHeight, tileWidth);
	if (!tileToSpawn) {
		return;
	}

	FVector locationToSpawn = tileToSpawn->GetActorLocation();
	ABaseUnit* newUnit = GetWorld()->SpawnActor<ABaseUnit>(unitClass, FVector(locationToSpawn.X, locationToSpawn.Y, 50), FRotator::ZeroRotator);
	newUnit->SetCurrentTile(tileToSpawn);
	mUnits.Add(newUnit);
}

void ALevelGameMode::UpdateUIForSelectedEntity()
{
	const ABaseUnit* unit = Cast<ABaseUnit>(mSelectedEntity);
	if (unit) {
		mLevelUIWidget->InitUnitActionsPanelWithUnit(unit);
	}
}

void ALevelGameMode::DrawZeppelinNeighbours() const
{
	if (!mUnits[0]) {
		return;
	}

	std::array<int32, 6> mNeighbours;
	mPathfinding->GetNeighboursIds(mUnits[0]->GetCurrentTile()->GetId(), mNeighbours);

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

void ALevelGameMode::DrawDistanceToSelectedEntityTile(ABaseTile* fromTile)
{
	auto entity = GetSelectedEntity();
	if (!entity) {
		return;
	}

	auto distance = GetDistanceBetweenTiles(fromTile, entity->GetCurrentTile());

	FString distanceStr = FString::Format(TEXT("{0}"), { distance });
	DrawDebugString(GetWorld(), FVector(0, -20, 50), distanceStr, fromTile, FColor::Cyan, 0.f);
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
