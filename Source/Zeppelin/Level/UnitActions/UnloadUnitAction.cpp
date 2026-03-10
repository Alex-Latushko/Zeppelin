// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/UnitActions/UnloadUnitAction.h"

#include "Components/TransportComponent.h"
#include "Messages/MessageBus.h"
#include "Messages/Messages.h"
#include "Level/Units/BaseUnit.h"
#include "Level/Input/MouseModes/MouseInputModeType.h"


void UUnloadUnitAction::Execute()
{
	FSetMouseInputMode msg;
	msg.newModeType = EMouseInputModeType::UnloadUnit;
	UMessageBus::Broadcast(mOwner->GetWorld(), msg);
}

bool UUnloadUnitAction::IsAvailable() const
{
	if (!mOwner) {
		return false;
	}

	return mOwner->HasTransportComponent();
}

bool UUnloadUnitAction::CanExecute() const
{
	if (!mOwner) {
		return false;
	}

	auto transportComponent = mOwner->GetTransportComponent();
	if (!transportComponent) {
		return false;
	}

	return (transportComponent->GetNumberOfUnitsOnBoard() > 0);
}
