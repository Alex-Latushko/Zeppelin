// Fill out your copyright notice in the Description page of Project Settings.


#include "ZeppelinUnit.h"

#include "Kismet/GameplayStatics.h"

#include "Components/UnitMovementComponent.h"

// Sets default values
AZeppelinUnit::AZeppelinUnit()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	tailMesh = CreateDefaultSubobject<UStaticMeshComponent>("Tail");
	tailMesh->SetupAttachment(bodyMesh);
}

// Called when the game starts or when spawned
void AZeppelinUnit::BeginPlay()
{
	Super::BeginPlay();
}

void AZeppelinUnit::RotateTail(float DeltaTime)
{
	bool isMoving = mUnitMovementComponent->IsUnitMoving();
	FRotator deltaTailRotation = FRotator(rotationSpeed * DeltaTime, 0, 0);
	tailMesh->AddLocalRotation(isMoving ? 3 * deltaTailRotation : deltaTailRotation);
}

// Called every frame
void AZeppelinUnit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	RotateTail(DeltaTime);
}

