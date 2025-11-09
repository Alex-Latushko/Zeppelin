// Fill out your copyright notice in the Description page of Project Settings.


#include "BazeZeppelinPawn.h"

// Sets default values
ABazeZeppelinPawn::ABazeZeppelinPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ABazeZeppelinPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABazeZeppelinPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ABazeZeppelinPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

