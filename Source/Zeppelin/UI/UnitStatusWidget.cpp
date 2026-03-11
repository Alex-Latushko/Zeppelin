// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UnitStatusWidget.h"

#include "UI/UnitTransportStatusWidget.h"

void UUnitStatusWidget::Init(ABaseUnit* owner)
{
	mOwner = owner;

	if (TransportStatusWidget) {
		TransportStatusWidget->Init(mOwner);
	}

	UpdateUnitStatus();
}

void UUnitStatusWidget::UpdateUnitStatus()
{
	if (TransportStatusWidget) {
		TransportStatusWidget->UpdateTransportStatus();
	}
}
