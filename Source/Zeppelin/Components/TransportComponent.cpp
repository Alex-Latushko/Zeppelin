// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/TransportComponent.h"

#include "Level/Units/BaseUnit.h"
#include "Level/LevelGameMode.h"
#include "Tiles/BaseTile.h"

#include "Messages/MessageBus.h"
#include "Messages/Messages.h"

// Sets default values for this component's properties
UTransportComponent::UTransportComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

// Called when the game starts
void UTransportComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

	ABaseUnit* owner = Cast<ABaseUnit>(GetOwner());
	if (!owner) {
		ensureMsgf(false, TEXT("Owner of the UTransportComponent must be a child of ABaseUnit!"));
		return;
	}

	mOwner = owner;
}

int32 UTransportComponent::GetCapacity() const
{
	return baseCapacity;
}

void UTransportComponent::LoadUnit(ABaseUnit* unit)
{
	if (!CanLoadUnit(unit)) {
		return;
	}

	unit->SetCurrentTile(nullptr);
	unit->SetActorHiddenInGame(true);
	unit->SetCurrentTransport(mOwner);

	auto levelGameMode = ALevelGameMode::GetLevelGameMode(mOwner->GetWorld());
	if (levelGameMode) {
		levelGameMode->SetSelectedEntity(nullptr);
	}

	mUnitsOnBoard.Add(unit);
	mSelectedUnitOnBoard = unit;
	mOwner->UpdateStatusWidget();

	FHideUnitActionsPanel msg;
	UMessageBus::Broadcast(mOwner->GetWorld(), msg);
}

void UTransportComponent::UnloadUnit(ABaseTile* toTile)
{
	if (!mSelectedUnitOnBoard || !toTile) {
		return;
	}

	if (!toTile->CanUnitEnterTile(mSelectedUnitOnBoard)) {
		return;
	}

	mUnitsOnBoard.Remove(mSelectedUnitOnBoard);
	mSelectedUnitOnBoard->SetCurrentTransport(nullptr);
	mSelectedUnitOnBoard->SetActorHiddenInGame(false);
	mSelectedUnitOnBoard->SetCurrentTile(toTile);
	auto locationToSpawn = toTile->GetActorLocation();
	locationToSpawn.Z = 50;
	mSelectedUnitOnBoard->SetActorLocation(locationToSpawn);
	mSelectedUnitOnBoard->ResetAllActionPoints();
	mSelectedUnitOnBoard = nullptr;
	mOwner->UpdateStatusWidget();
}

bool UTransportComponent::CanLoadUnit(ABaseUnit* unit)
{
	if (mUnitsOnBoard.Num() >= GetCapacity()) {
		return false;
	}

	// TODO
	// Set of allowed units, based on tags???

	return true;
}

int32 UTransportComponent::GetNumberOfUnitsOnBoard() const
{
	return mUnitsOnBoard.Num();
}

ABaseUnit* UTransportComponent::GetSelectedUnitOnBoard()
{
	return mSelectedUnitOnBoard;
}
