// Fill out your copyright notice in the Description page of Project Settings.


#include "HexTile.h"
#include <Components/StaticMeshComponent.h>
#include <Components/SceneComponent.h>

// Sets default values
AHexTile::AHexTile()
{

	mTileType = ETileType::HEX;

	mTerrainMesh = CreateDefaultSubobject<UStaticMeshComponent>("Terrain mesh");
	mTerrainMesh->SetupAttachment(mMesh);
}

void AHexTile::BeginPlay()
{
	ABaseTile::BeginPlay();

	if (mNeedRandomRotateTerrainMesh) {
		float angle = FMath::FRandRange(0.0f, 360.0f);
		FRotator delta = FRotator(0, angle, 0);
		mTerrainMesh->AddLocalRotation(delta, true);
	}
}
