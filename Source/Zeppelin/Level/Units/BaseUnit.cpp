// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Units/BaseUnit.h"

#include "Components/WidgetComponent.h"
#include "Components/DecalComponent.h"

#include "Level/UnitActions/UnitAction.h"
#include "Level/UnitActions/UnitActionsList.h"

#include "Components/UnitMovementComponent.h"
#include "Components/TransportComponent.h"
#include "Tiles/BaseTile.h"

#include "Messages/Messages.h"
#include "Messages/MessageBus.h"

#include "UI/UnitStatusWidget.h"

ABaseUnit::ABaseUnit() {
	mUnitMovementComponent = CreateDefaultSubobject<UUnitMovementComponent>("Movement");

	unitSelectionDecal = CreateDefaultSubobject<UDecalComponent>("UnitSelectionDecal");
	unitSelectionDecal->SetupAttachment(rootComponent);
	unitSelectionDecal->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	unitSelectionDecal->DecalSize = FVector(50.f, 85.f, 85.f);
	unitSelectionDecal->SetVisibility(false);
}

void ABaseUnit::OnSelected()
{
	unitSelectionDecal->SetVisibility(true);
	UE_LOG(LogTemp, Display, TEXT("Unit selected: %s"), *GetName());
}

void ABaseUnit::OnDeselected()
{
	unitSelectionDecal->SetVisibility(false);
	UE_LOG(LogTemp, Display, TEXT("Unit deselected: %s"), *GetName());
}

void ABaseUnit::SetCurrentTile(ABaseTile* tile)
{
	auto currentTile = GetCurrentTile();
	if (currentTile) {
		currentTile->RemoveUnitFromTile(this);
	}

	if (tile) {
		tile->SetUnitForTile(this);
	}

	AEntityOnMap::SetCurrentTile(tile);
}

void ABaseUnit::OnTurnStarted()
{
	RestoreActionPoints();
}

void ABaseUnit::CleanMovePath()
{
	mUnitMovementComponent->CleanMovePath();
}

void ABaseUnit::AddTileToMove(ABaseTile* tile)
{
	mUnitMovementComponent->AddTileToMove(tile);
}

int ABaseUnit::GetMovementForTerrain(ETerrainType terrainType) const
{
	return mUnitMovementComponent->GetMovementForTerrain(terrainType);
}

bool ABaseUnit::IsPawnMoving() const
{
	return mUnitMovementComponent->IsUnitMoving();
}

int32 ABaseUnit::GetActionPoints() const
{
	return mCurrentActionPoints;
}

bool ABaseUnit::HasActionPoints(int32 value)
{
	return mCurrentActionPoints >= value;
}

void ABaseUnit::RestoreActionPoints()
{
	SetCurrentActionPoints(GetMaxActionPoints());
}

void ABaseUnit::ResetAllActionPoints()
{
	SetCurrentActionPoints(0);
}

void ABaseUnit::SpendActionPoints(int32 pointsToSpend)
{
	int32 currentPoints = GetActionPoints();
	currentPoints -= pointsToSpend;

	SetCurrentActionPoints(currentPoints);
}

FText ABaseUnit::GetUnitName() const
{
	return mName;
}

const TArray<UUnitAction*>& ABaseUnit::GetUnitActions() const
{
	return mActions;
}

void ABaseUnit::SetCurrentTransport(ABaseUnit* transportUnit)
{
	mCurrentTransport = transportUnit;
}

UTransportComponent* ABaseUnit::GetTransportComponent()
{
	return GetComponentByClass<UTransportComponent>();
}

bool ABaseUnit::HasTransportComponent()
{
	return GetTransportComponent() != nullptr;
}

void ABaseUnit::UpdateStatusWidget()
{
	mUnitStatusWidget->UpdateUnitStatus();
}

void ABaseUnit::BeginPlay()
{
	Super::BeginPlay();

	InitActions();
	InitStatusWidget();

	UMessageBus::SubscribeWeakLambda<FTurnStarted>(this, [this](const FTurnStarted& message) {OnTurnStarted(); });
}

void ABaseUnit::SetCurrentActionPoints(int32 value)
{
	mCurrentActionPoints = value;

	if (mCurrentActionPoints < 0) {
		ensureMsgf(false, TEXT("Negative current move points!"));
		mCurrentActionPoints = 0;
	}

	FUnitActionPointChanged message;
	message.mUnit = this;
	UMessageBus::Broadcast(GetWorld(), message);
}

void ABaseUnit::InitActions()
{
	if (!mActionList) {
		ensureMsgf(false, TEXT("Add unit actions list to the unit %s"), *GetUnitName().ToString());
		return;
	}

	for (auto& actionClass : mActionList->UnitActions) {
		UUnitAction* action = NewObject<UUnitAction>(this, actionClass);
		action->Initialize(this);
		if (action->IsAvailable()) {
			mActions.Add(action);
		}
	}
}

void ABaseUnit::InitStatusWidget()
{
	mUnitStatusWidgetComponent = NewObject<UWidgetComponent>(this);
	mUnitStatusWidgetComponent->SetupAttachment(bodyMesh);
	mUnitStatusWidgetComponent->RegisterComponent();
	mUnitStatusWidgetComponent->SetWidgetClass(mUnitStatusWidgetClass);
	mUnitStatusWidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	mUnitStatusWidgetComponent->SetDrawSize(FVector2D(50, 25));
	mUnitStatusWidgetComponent->SetRelativeLocation(FVector(0, 0, 150));
	mUnitStatusWidget = Cast<UUnitStatusWidget>(mUnitStatusWidgetComponent->GetUserWidgetObject());

	mUnitStatusWidget->Init(this);
}

int32 ABaseUnit::GetMaxActionPoints() const
{
	int32 result = mBaseMaxActionPoints;

	//in future we can add here bonus points from skills or technology

	return result;
}
