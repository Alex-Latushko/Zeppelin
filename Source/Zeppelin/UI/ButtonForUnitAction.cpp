// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ButtonForUnitAction.h"
#include "Components/Button.h"
#include "Components/Image.h"

#include "Engine/Texture2D.h"

#include "Level/UnitActions/UnitAction.h"

void UButtonForUnitAction::Init(UUnitAction* action)
{
	if (!action) {
		ensureMsgf(false, TEXT("Cannot init ButtonWithIcon with nullptr action!"));
		return;
	}

	mAction = action;
}

void UButtonForUnitAction::NativeConstruct()
{
	Super::NativeConstruct();

	if (ActionButton) {
		ActionButton->OnClicked.AddDynamic(this, &UButtonForUnitAction::HandleClick);

		if (mAction) {
			SetIcon(mAction->GetIcon());
			ActionButton->SetToolTipText(mAction->GetTooltipeText());
		}
	}
}

void UButtonForUnitAction::NativeDestruct()
{
	ActionButton->OnClicked.RemoveDynamic(this, &UButtonForUnitAction::HandleClick);

	Super::NativeDestruct();
}

void UButtonForUnitAction::SetIcon(UTexture2D* texture)
{
	if (ButtonIcon && texture) {
		ButtonIcon->SetBrushFromTexture(texture);
	}
}

void UButtonForUnitAction::HandleClick()
{
	if (mAction) {
		mAction->Execute();
	}
}
