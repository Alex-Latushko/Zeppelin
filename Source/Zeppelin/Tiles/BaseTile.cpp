// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseTile.h"
#include <Components/StaticMeshComponent.h>
#include <Components/SceneComponent.h>

// Sets default values
ABaseTile::ABaseTile()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	mMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TileMesh"));

	mMesh->SetupAttachment(RootComponent);

}

void ABaseTile::OnSelected()
{
	UE_LOG(LogTemp, Display, TEXT("Clicked on Tile: {%d, %d}"), mIndexes.X, mIndexes.Y);
}

void ABaseTile::OnDeselected()
{
}

