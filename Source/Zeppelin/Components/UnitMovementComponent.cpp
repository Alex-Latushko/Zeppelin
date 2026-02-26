// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/UnitMovementComponent.h"

#include "Level/Units/BaseUnit.h"


// Sets default values for this component's properties
UUnitMovementComponent::UUnitMovementComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UUnitMovementComponent::AddTileToMove(ABaseTile* tile)
{
	if (!tile) {
		ensureMsgf(false, TEXT("Cann't add a nullptr tile!"));
		return;
	}

	mTilesToMove.push(tile);
	isMoving = true;
}

void UUnitMovementComponent::SetNextTileToMove(ABaseTile* nextTile)
{
	if (nextTile == mOwner->GetCurrentTile()) {
		return;
	}

	if (!nextTile->CanUnitEnterTile(mOwner)) {
		ensureMsgf(false, TEXT("Unit cannot enter a tile!"));
		isMoving = false;
		return;
	}

	mOwner->SetCurrentTile(nextTile);

	const FVector currentLocation = mOwner->GetActorLocation();
	FVector lockAtVector = nextTile->GetActorLocation() - currentLocation;
	FRotator lockAtRotation = FRotator(0.0, lockAtVector.Rotation().Yaw, 0.0);
	mOwner->SetActorRotation(lockAtRotation);

	FVector locationToMove = mOwner->GetCurrentTile()->GetActorLocation();
	locationToMove.Z = currentLocation.Z;
	mLocationToMove = locationToMove;

	const int32 movementCost = mOwner->GetMovementForTerrain(mTilesToMove.front()->GetTerrainType());
	mOwner->SpendActionPoints(movementCost);
}

int UUnitMovementComponent::GetMovementForTerrain(ETerrainType terrainType) const
{
	return mMovementPerTerrain[terrainType];
}

void UUnitMovementComponent::CleanMovePath()
{
	if (isMoving) {
		return;
	}

	mLocationToMove = mOwner->GetActorLocation();
	std::queue<ABaseTile*> emptyQueue;
	mTilesToMove.swap(emptyQueue);
}

bool UUnitMovementComponent::IsUnitMoving() const
{
	return isMoving;
}

// Called when the game starts
void UUnitMovementComponent::BeginPlay()
{
	Super::BeginPlay();

	auto owner = Cast<ABaseUnit>(GetOwner());
	if (!owner) {
		ensureMsgf(false, TEXT("Owner is not a ABaseUnit!"));
		return;
	}

	mOwner = owner;
	mLocationToMove = mOwner->GetActorLocation();

	if (mMovementPerTerrain.IsEmpty()) {
		ensureMsgf(false, TEXT("Set up data for MovementPerTerrain for %s Blueprint!"), *(mOwner->GetActorNameOrLabel()));
		return;
	}
}

void UUnitMovementComponent::Move(float DeltaTime)
{
	const FVector currentLocation = mOwner->GetActorLocation();
	if (currentLocation.Equals(mLocationToMove)) {
		if (mTilesToMove.empty()) {
			isMoving = false;
			return;
		}

		const int32 movementCost = mOwner->GetMovementForTerrain(mTilesToMove.front()->GetTerrainType());
		if (!mOwner->HasActionPoints(movementCost)) {
			isMoving = false;
			return;
		}

		SetNextTileToMove(mTilesToMove.front());
		mTilesToMove.pop();
	}

	const FVector newLocation = FMath::VInterpConstantTo(currentLocation, mLocationToMove, DeltaTime, movementSpeed);
	mOwner->SetActorLocation(newLocation);

	DrawDebugSphere(GetWorld(), mLocationToMove, 20, 32, FColor::Red, false);
}


// Called every frame
void UUnitMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (isMoving) {
		Move(DeltaTime);
	}
}

