// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AirUnit.h"

#include "ZeppelinUnit.generated.h"

UCLASS()
class ZEPPELIN_API AZeppelinUnit : public AAirUnit
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AZeppelinUnit();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void RotateTail(float DeltaTime);

protected:

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* tailMesh;

	UPROPERTY(EditAnywhere)
	float rotationSpeed;
};
