// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"

#include "Level/Input/MouseModes/MouseInputModeType.h"

#include "MouseInputModeManager.generated.h"

class UBaseMouseInputMode;

class UMouseInputModeDefault;
class UMouseInputModeMoveUnit;
class UMouseInputModeLoadUnit;
class UMouseInputModeUnloadUnit;

class ABaseTile;
class AHexFrame;

/**
 *
 */
UCLASS()
class ZEPPELIN_API UMouseInputModeManager : public ULocalPlayerSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	void Init(APlayerController* controller);
	void OnLeftButtonPressed();
	void OnRightButtonPressed();
	void OnLeftButtonClicked();
	void OnRightButtonClicked();
	void OnTick(float deltaTime);

	void SetMode(EMouseInputModeType newMode);

	ABaseTile* GetTileUnderCursor() const;

	APlayerController* GetPlayerController() const;
	AHexFrame* GetBaseHexFrame();

protected:
	void InitDataFromAsset();

protected:
	UPROPERTY()
	UBaseMouseInputMode* mCurrentMode;

	UPROPERTY()
	APlayerController* mPlayerController;

	UPROPERTY()
	TMap<EMouseInputModeType, UBaseMouseInputMode*> mInputModes;

	UPROPERTY()
	AHexFrame* mBaseHexFrame;
};
