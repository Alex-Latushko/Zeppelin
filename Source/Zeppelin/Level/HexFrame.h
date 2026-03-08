// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HexFrame.generated.h"

class UStaticMeshComponent;
class UMaterialInstanceDynamic;

UCLASS()
class ZEPPELIN_API AHexFrame : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHexFrame();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	void SetColor(const FLinearColor& color);

protected:
	USceneComponent* rootComponent;

	UPROPERTY(EditDefaultsOnly)
	UStaticMeshComponent* frameMesh;

	UPROPERTY()
	UMaterialInstanceDynamic* frameDynamicMaterial;
};
