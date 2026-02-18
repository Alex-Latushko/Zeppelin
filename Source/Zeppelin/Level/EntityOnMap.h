// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EntityOnMap.generated.h"

class ABaseTile;

UENUM(BlueprintType)
enum class EEntityDomain : uint8
{
	Invalid,
	Air,
	Ground,
	See,
	Max UMETA(Hidden)
};

UCLASS()
class ZEPPELIN_API AEntityOnMap : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEntityOnMap();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	ABaseTile* GetCurrentTile() const;
	virtual void SetCurrentTile(ABaseTile* tile);
	EEntityDomain GetEntityDomain() const;

	virtual void OnSelected();
	virtual void OnDeselected();

protected:
	ABaseTile* mCurrentTile;

	USceneComponent* rootComponent;

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* bodyMesh;

	UPROPERTY(EditAnywhere)
	EEntityDomain mDomain = EEntityDomain::Invalid;
};
