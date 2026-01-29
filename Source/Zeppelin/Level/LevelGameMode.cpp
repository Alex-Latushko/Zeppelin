// Fill out your copyright notice in the Description page of Project Settings.


#include "LevelGameMode.h"

#include "Kismet/GameplayStatics.h"

#include "../Interfaces/SelectableInterface.h"

ALevelGameMode* ALevelGameMode::GetGameModeForActor(AActor* actor)
{
	if (!actor) {
		return nullptr;
	}

	AGameModeBase* gameMode = UGameplayStatics::GetGameMode(actor->GetWorld());
	if (!gameMode) {
		return nullptr;
	}

	ALevelGameMode* levelGameMode = Cast<ALevelGameMode>(gameMode);

	return levelGameMode;
}

void ALevelGameMode::SetSelectedObject(ISelectableInterface* newObject)
{

	if (newObject == mSelectedObject) {
		return;
	}

	if (mSelectedObject) {
		mSelectedObject->OnDeselected();
	}

	mSelectedObject = newObject;

	if (mSelectedObject) {
		mSelectedObject->OnSelected();
	}
}

ISelectableInterface* ALevelGameMode::GetSelectedObject() const
{
	return mSelectedObject;
}
