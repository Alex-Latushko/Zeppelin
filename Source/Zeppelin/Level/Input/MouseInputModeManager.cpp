// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/Input/MouseInputModeManager.h"

#include "Level/Input/MouseInputModeDataAsset.h"
#include "Level/Input/MouseModes/BaseMouseInputMode.h"
#include "Level/Input/MouseModes/MouseInputModeDefault.h"
#include "Level/Input/MouseModes/MouseInputModeLoadUnit.h"
#include "Level/Input/MouseModes/MouseInputModeUnloadUnit.h"
#include "Level/Input/MouseModes/MouseInputModeMoveUnit.h"

#include "Level/LevelGameMode.h"
#include "Level/HexFrame.h"
#include "Settings/InteractionSettings.h"
#include "Tiles/BaseTile.h"

#include "Messages/Messages.h"
#include "Messages/MessageBus.h"

void UMouseInputModeManager::Initialize(FSubsystemCollectionBase& Collection)
{
	mInputModes.Add(EMouseInputModeType::Default, NewObject<UMouseInputModeDefault>(this));
	mInputModes.Add(EMouseInputModeType::LoadUnit, NewObject<UMouseInputModeLoadUnit>(this));
	mInputModes.Add(EMouseInputModeType::UnloadUnit, NewObject<UMouseInputModeUnloadUnit>(this));
	mInputModes.Add(EMouseInputModeType::MoveUnit, NewObject<UMouseInputModeMoveUnit>(this));

	InitDataFromAsset();
	//TODO destroy BaseHexFrame when leaving the level
}

void UMouseInputModeManager::Init(APlayerController* controller)
{
	mPlayerController = controller;

	SetMode(EMouseInputModeType::Default);

	// TODO correct dirty hack with mBaseHexFrame!
	UMessageBus::SubscribeWeakLambda<FSetMouseInputMode>(mBaseHexFrame, [this](const FSetMouseInputMode& message) {
		SetMode(message.newModeType);
	});
}

void UMouseInputModeManager::OnLeftButtonPressed()
{
	mCurrentMode->OnLeftButtonPressed();
}

void UMouseInputModeManager::OnRightButtonPressed()
{
	mCurrentMode->OnRightButtonPressed();
}

void UMouseInputModeManager::OnLeftButtonClicked()
{
	mCurrentMode->OnLeftButtonClicked();
}

void UMouseInputModeManager::OnRightButtonClicked()
{
	mCurrentMode->OnRightButtonClicked();
}

void UMouseInputModeManager::OnTick(float deltaTime)
{
	mCurrentMode->OnTick(deltaTime);
}

void UMouseInputModeManager::SetMode(EMouseInputModeType newMode)
{
	if (!mInputModes[newMode]) {
		ensureMsgf(false, TEXT("MouseInputModeType not set!"));
		return;
	}

	if (mCurrentMode) {
		mCurrentMode->ExitMode();
	}
	mCurrentMode = mInputModes[newMode];
	mCurrentMode->EnterMode(mPlayerController);
}

ABaseTile* UMouseInputModeManager::GetTileUnderCursor() const
{
	FHitResult hitResult;
	bool isHit = mPlayerController->GetHitResultUnderCursor(ECC_GameTraceChannel1, false, hitResult);
	if (!isHit) {
		return nullptr;
	}

	AActor* hitActor = hitResult.GetActor();
	if (!hitActor) {
		return nullptr;
	}

	return Cast<ABaseTile>(hitActor);
}

APlayerController* UMouseInputModeManager::GetPlayerController() const
{
	return mPlayerController;
}

AHexFrame* UMouseInputModeManager::GetBaseHexFrame()
{
	return mBaseHexFrame;
}

void UMouseInputModeManager::InitDataFromAsset()
{
	const UInteractionSettings* settings = GetDefault<UInteractionSettings>();
	if (!settings) {
		TEXT("Cann't get InteractionSettings!");
		return;
	}

	if (settings->mMouseInputModeDataAsset.IsNull()) {
		ensureMsgf(false, TEXT("Need to set up mMouseInputModeDataAsset in InteractionSettings!"));
		return;
	}
	auto dataAsset = settings->mMouseInputModeDataAsset.LoadSynchronous();

	mBaseHexFrame = GetWorld()->SpawnActor<AHexFrame>(dataAsset->DefaultHexFrameClass, FVector::ZeroVector, FRotator::ZeroRotator);
	mBaseHexFrame->SetActorHiddenInGame(true);

	for (auto [key, inputMode] : mInputModes) {
		inputMode->InitMode(this, dataAsset);
	}
}
