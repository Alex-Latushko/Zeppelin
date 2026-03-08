// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/HexFrame.h"

#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values
AHexFrame::AHexFrame()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	rootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SetRootComponent(rootComponent);

	frameMesh = CreateDefaultSubobject<UStaticMeshComponent>("Frame");
	frameMesh->SetupAttachment(rootComponent);
}

// Called when the game starts or when spawned
void AHexFrame::BeginPlay()
{
	Super::BeginPlay();

	frameDynamicMaterial = frameMesh->CreateDynamicMaterialInstance(0);
}

void AHexFrame::SetColor(const FLinearColor& color)
{
	if (frameDynamicMaterial) {
		frameDynamicMaterial->SetVectorParameterValue("BaseColor", color);
	}
}

