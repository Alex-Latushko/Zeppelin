// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/EntityOnMap.h"
#include "Tiles/BaseTile.h"

// Sets default values
AEntityOnMap::AEntityOnMap()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	rootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SetRootComponent(rootComponent);

	bodyMesh = CreateDefaultSubobject<UStaticMeshComponent>("Body");
	bodyMesh->SetupAttachment(rootComponent);
}

// Called when the game starts or when spawned
void AEntityOnMap::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEntityOnMap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

ABaseTile* AEntityOnMap::GetCurrentTile() const
{
	return mCurrentTile;
}

void AEntityOnMap::SetCurrentTile(ABaseTile* tile)
{
	mCurrentTile = tile;
}

EEntityDomain AEntityOnMap::GetEntityDomain() const
{
	return mDomain;
}

void AEntityOnMap::OnSelected()
{
}

void AEntityOnMap::OnDeselected()
{
}

