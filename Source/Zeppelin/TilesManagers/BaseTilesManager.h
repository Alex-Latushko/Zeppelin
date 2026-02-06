// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "../Tiles/BaseTile.h"
#include "BaseTilesManager.generated.h"

class TileMap;

UCLASS()
class ZEPPELIN_API ABaseTilesManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseTilesManager();

	UFUNCTION(BlueprintCallable)
	virtual void Restart();

	// point with a good view on the whole map
	UFUNCTION(BlueprintCallable)
	virtual FVector GetViewpoint() const;

	UFUNCTION(BlueprintCallable)
	virtual void SaveMap() const;

	UFUNCTION(BlueprintCallable)
	virtual void LoadMap();

	virtual void GenerateMap(TileMap& tileMap);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

protected:
	UPROPERTY(EditAnywhere, Category = "BaseGrid")
	int32 mGridHeight;

	UPROPERTY(EditAnywhere, Category = "BaseGrid")
	int32 mGridWidth;

	UPROPERTY(EditAnywhere, Category = "BaseGrid")
	int32 mTileMainSize = 200;

	TArray<TArray<ABaseTile*>> mTiles;

	UPROPERTY(EditAnywhere)
	bool mEnable = true;

};
