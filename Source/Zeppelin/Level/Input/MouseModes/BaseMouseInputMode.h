// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Level/Input/MouseModes/MouseInputModeType.h"
#include "BaseMouseInputMode.generated.h"

class UMouseInputModeManager;
class ABaseTile;
class AHexFrame;
class ALevelGameMode;
class UMouseInputModeDataAsset;

/**
 *
 */
UCLASS(Abstract)
class ZEPPELIN_API UBaseMouseInputMode : public UObject
{
	GENERATED_BODY()

public:
    virtual void OnLeftButtonPressed() {};
    virtual void OnRightButtonPressed() {};
    virtual void OnLeftButtonClicked() {};
    virtual void OnRightButtonClicked() {};
    virtual void OnTick(float deltaTime);

    virtual void InitMode(UMouseInputModeManager* modeManager, UMouseInputModeDataAsset* dataAsset);
    virtual void EnterMode(APlayerController* playerController);
    virtual void ExitMode();

protected:
    ABaseTile* GetTileUnderCursor() const;

    virtual void ProcessHexFrame();
    virtual bool IsCurrentTileSuitable();

    void ReturnToDefaultMode() const;

protected:
    UPROPERTY()
    UMouseInputModeManager* mModeManager;

    UPROPERTY()
    APlayerController* mPlayerController;

    EMouseInputModeType mModeType;

    FLinearColor mInactiveTileColor;
    FLinearColor mActiveTileColor;

    ABaseTile* mCurrentTile;
    AHexFrame* mHexFrame;
    ALevelGameMode* mLevelGameMode;
};
