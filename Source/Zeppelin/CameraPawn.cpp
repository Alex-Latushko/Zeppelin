// Fill out your copyright notice in the Description page of Project Settings.


#include "CameraPawn.h"

#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"

#include "Kismet/GameplayStatics.h"

#include "Tiles/BaseTile.h"
#include "Interfaces/SelectableInterface.h"
#include "Level/LevelGameMode.h"
#include "Level/TurnManager.h"
#include "Messages/MessageBus.h"
#include "Messages/Messages.h"

// Sets default values
ACameraPawn::ACameraPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	rootComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	SetRootComponent(rootComponent);

	springArmComponent = CreateDefaultSubobject<USpringArmComponent>("SpringArm");
	springArmComponent->SetupAttachment(rootComponent);

	cameraComponent = CreateDefaultSubobject<UCameraComponent>("Camera");
	cameraComponent->SetupAttachment(springArmComponent);
}

// Called when the game starts or when spawned
void ACameraPawn::BeginPlay()
{
	Super::BeginPlay();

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


	UEnhancedInputLocalPlayerSubsystem* subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(localPlayer);
	if (!subsystem) {
		return;
	}

	subsystem->AddMappingContext(inputMappingContext, 0);

	SetStartPosition();

	UMessageBus::SubscribeWeakLambda<FMapLoaded>(this, [this](const FMapLoaded& message) {SetStartPosition(); });
}

void ACameraPawn::MoveForward(const FInputActionValue& inputActionValue)
{
	float direction = inputActionValue.Get<float>();

	const float deltaTime = UGameplayStatics::GetWorldDeltaSeconds(GetWorld());
	FVector delta = FVector(movementSpeed * direction * deltaTime, 0, 0);

	AddActorLocalOffset(delta, true);
}

void ACameraPawn::MoveRight(const FInputActionValue& inputActionValue)
{
	float direction = inputActionValue.Get<float>();

	const float deltaTime = UGameplayStatics::GetWorldDeltaSeconds(GetWorld());
	FVector delta = FVector(0, movementSpeed * direction * deltaTime, 0);

	AddActorLocalOffset(delta, true);
}

void ACameraPawn::Zoom(const FInputActionValue& inputActionValue)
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

void ACameraPawn::OnTileClick()
{
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!playerController) {
		return;
	}

	FHitResult hitResult;
	bool isHit = playerController->GetHitResultUnderCursor(ECC_GameTraceChannel1, false, hitResult);
	if (!isHit) {
		return;
	}

	AActor* hitActor = hitResult.GetActor();
	if (!hitActor) {
		return;
	}

	ISelectableInterface* clickedInterface = Cast<ISelectableInterface>(hitActor);
	if (!clickedInterface) 
	{
		return;
	}

	ABaseTile* baseTile = Cast<ABaseTile>(hitActor);
	if (!baseTile)
	{
		return;
	}

	if (baseTile->IsTileEmpty()) {
		return;
	}

	auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	gameMode->SelectTile(baseTile);
}

void ACameraPawn::OnDoubleClick()
{
	APlayerController* playerController = Cast<APlayerController>(Controller);
	if (!playerController) {
		return;
	}

	FHitResult hitResult;
	bool isHit = playerController->GetHitResultUnderCursor(ECC_GameTraceChannel1, false, hitResult);
	if (!isHit) {
		return;
	}

	AActor* hitActor = hitResult.GetActor();
	if (!hitActor) {
		return;
	}

	ABaseTile* clickedTile = Cast<ABaseTile>(hitActor);
	if (!clickedTile)
	{
		return;
	}

	auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	gameMode->TryMoveToTile(clickedTile);
}

void ACameraPawn::SaveMap()
{
	const auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	gameMode->SaveMap();
}

void ACameraPawn::LoadMap()
{
	auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	gameMode->LoadGame();
	SetActorLocation(gameMode->GetStartPositionForPlayer());
}

void ACameraPawn::CompleteTurn()
{
	auto turnManager = GetWorld()->GetSubsystem<UTurnManager>();
	if (!turnManager) {
		return;
	}

	turnManager->TryToCompleteTurn();
}

void ACameraPawn::SetStartPosition()
{
	auto gameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
	if (!gameMode) {
		return;
	}

	SetActorLocation(gameMode->GetStartPositionForPlayer());
}


// Called every frame
void ACameraPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* enhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!enhancedInputComponent) {
		return;
	}

	enhancedInputComponent->BindAction(moveForwardAction, ETriggerEvent::Triggered, this, &ACameraPawn::MoveForward);

	enhancedInputComponent->BindAction(moveRightAction, ETriggerEvent::Triggered, this, &ACameraPawn::MoveRight);
	enhancedInputComponent->BindAction(ZoomAction, ETriggerEvent::Triggered, this, &ACameraPawn::Zoom);

	enhancedInputComponent->BindAction(MouseLeftButtonClickAction, ETriggerEvent::Triggered, this, &ACameraPawn::OnTileClick);
	enhancedInputComponent->BindAction(MouseLeftButtonDoubleClickAction, ETriggerEvent::Triggered, this, &ACameraPawn::OnDoubleClick);
	enhancedInputComponent->BindAction(SaveMapAction, ETriggerEvent::Completed, this, &ACameraPawn::SaveMap);
	enhancedInputComponent->BindAction(LoadMapAction, ETriggerEvent::Completed, this, &ACameraPawn::LoadMap);
	enhancedInputComponent->BindAction(CompleteTurnAction, ETriggerEvent::Completed, this, &ACameraPawn::CompleteTurn);
}

