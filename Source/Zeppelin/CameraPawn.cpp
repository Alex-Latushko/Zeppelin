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
#include "Level/Input/MouseInputModeManager.h"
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

	mPlayerController = playerController;

	playerController->bShowMouseCursor = true;
	playerController->bEnableClickEvents = true;
	playerController->bEnableMouseOverEvents = true;

	ULocalPlayer* localPlayer = playerController->GetLocalPlayer();
	if (!localPlayer) {
		return;
	}

	UEnhancedInputLocalPlayerSubsystem* subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(localPlayer);
	if (!subsystem) {
		return;
	}

	subsystem->AddMappingContext(inputMappingContext, 0);

	mMouseInputModeManager = ULocalPlayer::GetSubsystem<UMouseInputModeManager>(localPlayer);
	if (!mMouseInputModeManager) {
		ensureMsgf(false, TEXT("MouseInputModeManager not set up!"));
	}
	mMouseInputModeManager->Init(playerController);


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

void ACameraPawn::OnLeftButtonClicked()
{
	if (mMouseInputModeManager) {
		mMouseInputModeManager->OnLeftButtonClicked();
	}
}

void ACameraPawn::OnRightButtonClicked()
{
	if (mMouseInputModeManager) {
		mMouseInputModeManager->OnRightButtonClicked();
	}
}

// Called every frame
void ACameraPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (mMouseInputModeManager) {
		mMouseInputModeManager->OnTick(DeltaTime);
	}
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

	enhancedInputComponent->BindAction(PrimaryClickAction, ETriggerEvent::Completed, this, &ACameraPawn::OnLeftButtonClicked);
	enhancedInputComponent->BindAction(SecondaryClickAction, ETriggerEvent::Completed, this, &ACameraPawn::OnRightButtonClicked);
	enhancedInputComponent->BindAction(SaveMapAction, ETriggerEvent::Completed, this, &ACameraPawn::SaveMap);
	enhancedInputComponent->BindAction(LoadMapAction, ETriggerEvent::Completed, this, &ACameraPawn::LoadMap);
	enhancedInputComponent->BindAction(CompleteTurnAction, ETriggerEvent::Completed, this, &ACameraPawn::CompleteTurn);
}

