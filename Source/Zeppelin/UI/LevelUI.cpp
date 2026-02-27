// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/LevelUI.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

#include "Level/LevelGameMode.h"
#include "Level/TurnManager.h"

#include "Messages/MessageBus.h"
#include "Messages/Messages.h"

#include "UI/UnitActionsPanel.h"

void ULevelUI::InitUnitActionsPanelWithUnit(const ABaseUnit* unit)
{
    if (unit && UnitActionsPanel) {
        UnitActionsPanel->SetVisibility(ESlateVisibility::Visible);
        UnitActionsPanel->InitWithUnit(unit);
    }
}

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

    if (CompleteTurnButton) {
        CompleteTurnButton->OnClicked.AddDynamic(
            this,
            &ULevelUI::HandleCompleteTurnButtonClicked
        );
    }

    if (TurnNumberTextBlock) {
        UMessageBus::SubscribeWeakLambda<FTurnStarted>(this, [this](const FTurnStarted& message) {UpdateTurnNumber(); });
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

void ULevelUI::HandleCompleteTurnButtonClicked()
{
    auto turnManager = GetWorld()->GetSubsystem<UTurnManager>();
    if (!turnManager) {
        return;
    }

    turnManager->TryToCompleteTurn();
}

void ULevelUI::UpdateTurnNumber()
{
    auto turnManager = GetWorld()->GetSubsystem<UTurnManager>();
    if (!turnManager) {
        return;
    }

    int32 turnNumber = turnManager->GetTurnNumber();
    TurnNumberTextBlock->SetText(FText::Format(FText::FromString(TEXT("Turn: {0}")), FText::AsNumber(turnNumber)));
}
