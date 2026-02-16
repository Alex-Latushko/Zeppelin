// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"

#include "Interfaces/SelectableInterface.h"
#include "TilesManagers/TerrainType.h"

#include "BazeZeppelinPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UPointLightComponent;

class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

class ABaseTile;
class UUnitMovementComponent;

UCLASS()
class ZEPPELIN_API ABazeZeppelinPawn : public APawn, public ISelectableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ABazeZeppelinPawn();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void OnSelected() override;
	virtual void OnDeselected() override;

	void AddTileToMove(ABaseTile* tile);
	int GetMovementForTerrain(ETerrainType terrainType) const;
	const ABaseTile* GetCurrentTile() const;
	void SetCurrentTile(ABaseTile* tile);

	bool IsPawnMoving() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void RotateTail(float DeltaTime);
	void MoveForward();
	void Rotate(const FInputActionValue& inputActionValue);
	void Zoom(const FInputActionValue& inputActionValue);
	void OnTileClick();

protected:
	USceneComponent* rootComponent;

	UPROPERTY(EditAnywhere)
	UUnitMovementComponent* mUnitMovementComponent;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* bodyMesh;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* tailMesh;

	UPROPERTY(EditAnywhere)
	USpringArmComponent* springArmComponent;

	UPROPERTY(EditAnywhere)
	UCameraComponent* cameraComponent;

	UPROPERTY(EditAnywhere)
	UPointLightComponent* pointLightComponent;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* inputMappingContext;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* moveForwardAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* rotateAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ZoomAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MouseLeftButtonClickAction;

	UPROPERTY(EditAnywhere)
	float movementSpeed;

	UPROPERTY(EditAnywhere)
	float rotationSpeed;

	UPROPERTY(EditAnywhere, Category = "Zoom")
	float maxArmLength = 1500;

	UPROPERTY(EditAnywhere, Category = "Zoom")
	float minArmLength = 300;

	UPROPERTY(EditAnywhere, Category = "Zoom")
	float deltaArmLength = 50;

	ABaseTile* mCurrentTile;
};
