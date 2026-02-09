// Fill out your copyright notice in the Description page of Project Settings.


#include "BazeZeppelinPawn.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/PointLightComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

#include "Kismet/GameplayStatics.h"

#include "../Tiles/BaseTile.h"

// Sets default values
ABazeZeppelinPawn::ABazeZeppelinPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	rootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SetRootComponent(rootComponent);

	bodyMesh = CreateDefaultSubobject<UStaticMeshComponent>("Body");
	bodyMesh->SetupAttachment(rootComponent);

	tailMesh = CreateDefaultSubobject<UStaticMeshComponent>("Tail");
	tailMesh->SetupAttachment(bodyMesh);

	pointLightComponent = CreateDefaultSubobject<UPointLightComponent>("SelectedMarker");
	pointLightComponent->SetupAttachment(bodyMesh);
	pointLightComponent->SetVisibility(false);

	springArmComponent = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	springArmComponent->SetupAttachment(bodyMesh);

	cameraComponent = CreateDefaultSubobject<UCameraComponent>("Camera");
	cameraComponent->SetupAttachment(springArmComponent);
}

void ABazeZeppelinPawn::AddPointToMove(FVector2D pointToMove, int tileId)
{
	FVector newPointToMove = FVector{ pointToMove.X, pointToMove.Y, mZCoordinate };
	mPointsToMove.push({ newPointToMove, tileId });

	shouldMove = true;
}

void ABazeZeppelinPawn::SetPointToMove(LocationToMove locationToMove)
{
	const FVector currentLocation = GetActorLocation();
	mLocationToMove.pointToMove = locationToMove.pointToMove;
	mLocationToMove.tileIdToMove = locationToMove.tileIdToMove;
	if (currentLocation.Equals(mLocationToMove.pointToMove)) {
		return;
	}

	FVector lockAtVector = mLocationToMove.pointToMove - currentLocation;
	FRotator lockAtRotation = FRotator(0.0, lockAtVector.Rotation().Yaw, 0.0);
	SetActorRotation(lockAtRotation);
}

int ABazeZeppelinPawn::GetMovementForTerrain(ETerrainType terrainType) const
{
	return mMovementPerTerrain[terrainType];
}

int ABazeZeppelinPawn::GetCurrentTileId() const
{
	return mLocationToMove.tileIdToMove;
}

void ABazeZeppelinPawn::SetCurrentTileId(int value)
{
	mLocationToMove.tileIdToMove = value;
}

bool ABazeZeppelinPawn::IsPawnMoving() const
{
	return shouldMove;
}

// Called when the game starts or when spawned
void ABazeZeppelinPawn::BeginPlay()
{
	Super::BeginPlay();


	mLocationToMove.pointToMove = GetActorLocation();
	mZCoordinate = GetActorLocation().Z;

	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!playerController) {
		return;
	}

	playerController->bShowMouseCursor = true;
	playerController->bEnableClickEvents = true;
	playerController->bEnableMouseOverEvents = true;

	ULocalPlayer* localPlayer = playerController->GetLocalPlayer();
	if (!localPlayer) {
		return;
	}
	UEnhancedInputComponent;


	UEnhancedInputLocalPlayerSubsystem* subsystem =	ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(localPlayer);
	if (!subsystem) {
		return;
	}

	subsystem->AddMappingContext(inputMappingContext, 0);
}

void ABazeZeppelinPawn::Move(float DeltaTime)
{
	const FVector currentLocation = GetActorLocation();
	if (currentLocation.Equals(mLocationToMove.pointToMove)) {
		if (mPointsToMove.empty()) {
			shouldMove = false;
			return;
		}
		
		SetPointToMove(mPointsToMove.front());
		mPointsToMove.pop();
	}

	DrawDebugSphere(GetWorld(), mLocationToMove.pointToMove, 20, 32, FColor::Red, false);

	const FVector newLocation = FMath::VInterpConstantTo(currentLocation, mLocationToMove.pointToMove, DeltaTime, movementSpeed);
	SetActorLocation(newLocation);

	FRotator deltaTailRotation = FRotator(movementSpeed * DeltaTime * 10, 0, 0);
	tailMesh->AddLocalRotation(deltaTailRotation);
}

void ABazeZeppelinPawn::MoveForward()
{
	const float deltaTime = UGameplayStatics::GetWorldDeltaSeconds(GetWorld());
	FVector delta = FVector(movementSpeed * deltaTime, 0, 0);
	
	AddActorLocalOffset(delta, true);

	FRotator deltaTailRotation = FRotator(movementSpeed * deltaTime, 0, 0);
	tailMesh->AddLocalRotation(deltaTailRotation);
}

void ABazeZeppelinPawn::Rotate(const FInputActionValue& inputActionValue)
{
	float value = inputActionValue.Get<float>();
	const float deltaTime = GetWorld()->GetDeltaSeconds();
	FRotator delta = FRotator(0, value * rotationSpeed * deltaTime, 0);

	AddActorLocalRotation(delta, true);
}

void ABazeZeppelinPawn::Zoom(const FInputActionValue& inputActionValue)
{
	float value = inputActionValue.Get<float>();
	float currentArmLength = springArmComponent->TargetArmLength;
	currentArmLength += value * deltaArmLength;

	if (currentArmLength > maxArmLength) {
		currentArmLength = maxArmLength;
	}

	if (currentArmLength < minArmLength) {
		currentArmLength = minArmLength;
	}

	springArmComponent->TargetArmLength = currentArmLength;
}

void ABazeZeppelinPawn::OnTileClick()
{

	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!playerController) {
		return;
	}

	FHitResult hitResult;
	bool isHit = playerController->GetHitResultUnderCursor(ECC_Visibility, false, hitResult);
	if (!isHit) {
		return;
	}

	AActor* hitActor = hitResult.GetActor();
	if (!hitActor) {
		return;
	}

	ABaseTile* tileClicked = Cast<ABaseTile>(hitActor);
	if (!tileClicked) {
		return;
	}

	UE_LOG(LogTemp, Display, TEXT("Clicked on Tile: {%d, %d}"), tileClicked->GetIndexes().X, tileClicked->GetIndexes().Y);
}


// Called every frame
void ABazeZeppelinPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (shouldMove) {
		Move(DeltaTime);
	}
}

// Called to bind functionality to input
void ABazeZeppelinPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* enhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!enhancedInputComponent) {
		return;
	}

	enhancedInputComponent->BindAction(moveForwardAction, ETriggerEvent::Triggered, this, &ABazeZeppelinPawn::MoveForward);

	enhancedInputComponent->BindAction(rotateAction, ETriggerEvent::Triggered, this, &ABazeZeppelinPawn::Rotate);
	enhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &ABazeZeppelinPawn::Zoom);

	enhancedInputComponent->BindAction(MouseLeftButtonClickAction, ETriggerEvent::Triggered, this, &ABazeZeppelinPawn::OnTileClick);
}

void ABazeZeppelinPawn::OnSelected()
{
	pointLightComponent->SetVisibility(true);
	UE_LOG(LogTemp, Display, TEXT("Zepelin selected"));
}

void ABazeZeppelinPawn::OnDeselected()
{
	pointLightComponent->SetVisibility(false);
}

