// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CameraPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;

class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

class ABaseTile;

//Messages
struct FMapLoaded;

UCLASS()
class ZEPPELIN_API ACameraPawn : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACameraPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void MoveForward(const FInputActionValue& inputActionValue);
	void MoveRight(const FInputActionValue& inputActionValue);
	void Zoom(const FInputActionValue& inputActionValue);
	void OnTileClick();
	void OnDoubleClick();
	void SaveMap();
	void LoadMap();
	void CompleteTurn();
	void SetStartPosition();

	ABaseTile* GetTileUnderCursor() const;
	void ProcessHexFrame();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	USceneComponent* rootComponent;

	APlayerController* mPlayerController;

	AActor* mHexFrame;

	ABaseTile* mCurrentTile;

	UPROPERTY(EditAnywhere)
	USpringArmComponent* springArmComponent;

	UPROPERTY(EditAnywhere)
	UCameraComponent* cameraComponent;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* inputMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* moveForwardAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* moveRightAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ZoomAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLeftButtonClickAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLeftButtonDoubleClickAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SaveMapAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LoadMapAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* CompleteTurnAction;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AActor> HexFrameClass;

	UPROPERTY(EditAnywhere)
	float movementSpeed = 200;

	UPROPERTY(EditAnywhere, Category = "Zoom")
	float maxArmLength = 1500;

	UPROPERTY(EditAnywhere, Category = "Zoom")
	float minArmLength = 300;

	UPROPERTY(EditAnywhere, Category = "Zoom")
	float deltaArmLength = 50;
};
