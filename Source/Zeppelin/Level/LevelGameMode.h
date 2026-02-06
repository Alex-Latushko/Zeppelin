// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "Level/TileMap.h"

#include "LevelGameMode.generated.h"


class ISelectableInterface;
class ABazeZeppelinPawn;
class ABaseTile;
class AHexTilesManager;

/**
 * 
 */
UCLASS()
class ZEPPELIN_API ALevelGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	static ALevelGameMode* GetGameModeForActor(AActor* actor);

	void SetSelectedObject(ISelectableInterface* newObject);
	ISelectableInterface* GetSelectedObject() const;
	void TryMoveToTile(ABaseTile* tile);
	const TileMap& GetTileMap() const;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void GenerateMap();

protected:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AHexTilesManager> mHexTilesManagerType;

	ISelectableInterface* mSelectedObject;

	ABazeZeppelinPawn* mZepellin;

	TileMap mTileMap;
};
