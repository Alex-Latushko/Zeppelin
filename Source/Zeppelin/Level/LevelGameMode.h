// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "Level/HexMapPathfinding.h"
#include "Level/TileMap.h"

#include "LevelGameMode.generated.h"

class ISelectableInterface;
class ABazeZeppelinPawn;
class ABaseTile;
class AHexTilesManager;

class UNiagaraSystem;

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

	static ALevelGameMode* GetGameModeForActor(AActor* actor);

	void SetSelectedObject(ISelectableInterface* newObject);
	ISelectableInterface* GetSelectedObject() const;
	void TryMoveToTile(ABaseTile* tile);
	const TileMap& GetTileMap() const;

	FVector GetStartPositionForPlayer() const;

	void SaveMap() const;
	void LoadGame();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void GenerateMap();

protected:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AHexTilesManager> mHexTilesManagerType;

	UPROPERTY(EditAnywhere)
	TSubclassOf<ABazeZeppelinPawn> mZepellinType;

	UPROPERTY(EditAnywhere)
	UNiagaraSystem* mMoveToTileParticles;

	ISelectableInterface* mSelectedObject;

	ABazeZeppelinPawn* mZepellin;

	TileMap mTileMap;
	std::unique_ptr<HexMapPathfinding> mPathfinding;
	std::vector<ABaseTile*> mPath;

	FVector mStartPositionForPlayer;
};