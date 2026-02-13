// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/LevelUI.h"

#include "Components/Button.h"

#include "Level/LevelGameMode.h"

void ULevelUI::NativeConstruct()
{
    Super::NativeConstruct();

    if (SaveMapButton) {
        SaveMapButton->OnClicked.AddDynamic(
            this,
            &ULevelUI::HandleSaveMapButtonClicked
        );
    }

    if (LoadMapButton) {
        LoadMapButton->OnClicked.AddDynamic(
            this,
            &ULevelUI::HandleLoadMapButtonClicked
        );
    }

    if (ShowTileIndexesButton) {
        ShowTileIndexesButton->OnClicked.AddDynamic(
            this,
            &ULevelUI::HandleShowTileIndexesButtonClicked
        );
    }
}

void ULevelUI::HandleSaveMapButtonClicked()
{
    ALevelGameMode* levelGameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
    if (!levelGameMode) {
        return;
    }

    levelGameMode->SaveMap();
}

void ULevelUI::HandleLoadMapButtonClicked()
{
    ALevelGameMode* levelGameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
    if (!levelGameMode) {
        return;
    }

    levelGameMode->LoadGame();
}

void ULevelUI::HandleShowTileIndexesButtonClicked()
{
    ALevelGameMode* levelGameMode = ALevelGameMode::GetLevelGameMode(GetWorld());
    if (!levelGameMode) {
        return;
    }

    levelGameMode->ToggleDrawTilesIndexes();
}
