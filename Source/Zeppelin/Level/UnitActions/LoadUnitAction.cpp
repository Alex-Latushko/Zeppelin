// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/UnitActions/LoadUnitAction.h"

#include "Messages/MessageBus.h"
#include "Messages/Messages.h"
#include "Level/Units/BaseUnit.h"
#include "Level/Input/MouseModes/MouseInputModeType.h"

void ULoadUnitAction::Execute()
{
	FSetMouseInputMode msg;
	msg.newModeType = EMouseInputModeType::LoadUnit;
	UMessageBus::Broadcast(mOwner->GetWorld(), msg);
}
