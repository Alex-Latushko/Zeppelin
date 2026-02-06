// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseTilesManager.h"

// Sets default values
ABaseTilesManager::ABaseTilesManager()
{
 	
}

// Called when the game starts or when spawned
void ABaseTilesManager::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABaseTilesManager::Restart()
{
	// do nothing
}

FVector ABaseTilesManager::GetViewpoint() const
{
	return {1, 2, 3};
}

void ABaseTilesManager::SaveMap() const {

}

void ABaseTilesManager::LoadMap() {

}

void ABaseTilesManager::GenerateMap(TileMap& tileMap)
{
}

