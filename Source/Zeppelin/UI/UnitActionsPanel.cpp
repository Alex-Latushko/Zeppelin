// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/UnitActionsPanel.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"

#include "Level/Units/BaseUnit.h"
#include "Level/UnitActions/UnitAction.h"

#include "UI/ButtonForUnitAction.h"


void UUnitActionsPanel::InitWithUnit(const ABaseUnit* unit)
{
	if (!unit) {
		return;
	}
	mBaseUnit = unit;

	if (UnitNameTextBlock) {
		UnitNameTextBlock->SetText(mBaseUnit->GetUnitName());
	}

	if (ActionPointsTextBlock) {
		const int32 currentActionPoints = mBaseUnit->GetActionPoints();
		const int32 maxActionPoints = mBaseUnit->GetMaxActionPoints();
		ActionPointsTextBlock->SetText(FText::Format(FText::FromString(mActionPointsText + TEXT("{0} / {1}")), FText::AsNumber(currentActionPoints), FText::AsNumber(maxActionPoints)));
	}

	if (UnitActionsWrapBox) {
		UnitActionsWrapBox->ClearChildren();
		auto unitActions = unit->GetUnitActions();
		for (const auto action : unitActions) {

			if (!action->IsAvailable()) {
				continue;
			}

			UButtonForUnitAction* buttonWithIcon = CreateWidget<UButtonForUnitAction>(this, ButtonWithIconClass);
			buttonWithIcon->Init(action);

			UnitActionsWrapBox->AddChild(buttonWithIcon);
		}
	}
}
