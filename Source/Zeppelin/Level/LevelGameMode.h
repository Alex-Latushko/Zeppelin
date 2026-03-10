// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "Level/HexMapPathfinding.h"
#include "Level/TileMap.h"

#include "LevelGameMode.generated.h"

class ISelectableInterface;
class ABaseTile;
class AHexTilesManager;
class AEntityOnMap;
class ABaseUnit;

class UNiagaraSystem;
class ULevelUI;

/**
 * 
 */
UCLASS()
class ZEPPELIN_API ALevelGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	ALevelGameMode();
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	static ALevelGameMode* GetLevelGameMode(UWorld* world);

	void SelectTile(ABaseTile* tile);
	void SetSelectedEntity(AEntityOnMap* newEntity);
	AEntityOnMap* GetSelectedEntity() const;
	ABaseUnit* GetSelectedUnit() const;
	void TryMoveToTile(ABaseTile* tile);
	const TileMap& GetTileMap() const;

	FVector GetStartPositionForPlayer() const;

	void SaveMap() const;
	void LoadGame();

	void GetNeighbourTilesId(int32 tileId, std::array<int32, 6>& neighboursIds);
	// distance in the grid units
	int32 GetDistanceBetweenTiles(const ABaseTile* fromTile, const ABaseTile* toTile) const;

// Debug
	void ToggleDrawTilesIndexes();
	void DrawDistanceToSelectedEntityTile(ABaseTile* fromTile);
//
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void GenerateMap();

	void InitUI();
	void InitTurnManager();
	void InitSubcriptions();
	void SpawnUnit(TSubclassOf<ABaseUnit> unitClass, int tileHeight, int tileWidth);

	void UpdateUIForSelectedEntity();

//Debug
	void DrawZeppelinNeighbours() const;
	void DrawTilesIndexes() const;
//

protected:
	UPROPERTY(EditAnywhere)
	TSubclassOf<ULevelUI> mLevelUIWidgetClass;

	ULevelUI* mLevelUIWidget;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AHexTilesManager> mHexTilesManagerType;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ABaseUnit> mZepellinType;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ABaseUnit> mTestLandUnit;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* mMoveToTileParticles;

	TileMap mTileMap;
	std::unique_ptr<HexMapPathfinding> mPathfinding;
	std::vector<ABaseTile*> mPath;

	TArray<ABaseUnit*> mUnits;
	AEntityOnMap* mSelectedEntity;

	FVector mStartPositionForPlayer;

	//Debug
	bool mShouldDrawTilesIndexes = false;
	//
};