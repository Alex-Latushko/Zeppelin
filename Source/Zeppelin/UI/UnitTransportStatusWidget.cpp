// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UnitTransportStatusWidget.h"

#include "Components/TextBlock.h"

#include "Level/Units/BaseUnit.h"
#include "Components/TransportComponent.h"

void UUnitTransportStatusWidget::Init(ABaseUnit* owner)
{
	mOwner = owner;
	UpdateTransportStatus();
}

void UUnitTransportStatusWidget::UpdateTransportStatus()
{
	bool shouldShowTransportStatus = false;
	if (mOwner) {
		auto transportComponent = mOwner->GetTransportComponent();
		if (transportComponent) {
			int32 numberOfUnitsOnBoard = transportComponent->GetNumberOfUnitsOnBoard();
			shouldShowTransportStatus = numberOfUnitsOnBoard > 0 ? true : false;
			UnitsOnBoardTextBlock->SetText(FText::AsNumber(numberOfUnitsOnBoard));
		}
	}

	this->SetVisibility(shouldShowTransportStatus ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}
