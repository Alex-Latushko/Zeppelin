// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/LevelUI.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

#include "Level/LevelGameMode.h"
#include "Level/TurnManager.h"
#include "Level/LevelInventory.h"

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

    UMessageBus::SubscribeWeakLambda<FTurnStarted>(this, [this](const FTurnStarted& message) {UpdateTurnNumber();});
    UMessageBus::SubscribeWeakLambda<FHideUnitActionsPanel>(this, [this](const FHideUnitActionsPanel& message) {HideUnitActionsPanel();});

    mResourceTextBlocks.Add(EResourceType::Food, FoodAmountTextBlock);
    mResourceTextBlocks.Add(EResourceType::Wood, WoodAmountTextBlock);
    mResourceTextBlocks.Add(EResourceType::Metal, MetalAmountTextBlock);
    mResourceTextBlocks.Add(EResourceType::Spice, SpiceAmountTextBlock);
    mResourceTextBlocks.Add(EResourceType::Gold, GoldAmountTextBlock);

    UpdateResourcesAmounts();
    UMessageBus::SubscribeWeakLambda<FResourceAmountChanged>(this, [this](const FResourceAmountChanged& message) {UpdateResourcesAmounts();});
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
    if (!TurnNumberTextBlock) {
        return;
    }

    auto turnManager = GetWorld()->GetSubsystem<UTurnManager>();
    if (!turnManager) {
        return;
    }

    int32 turnNumber = turnManager->GetTurnNumber();
    TurnNumberTextBlock->SetText(FText::Format(FText::FromString(TEXT("Turn: {0}")), FText::AsNumber(turnNumber)));
}

void ULevelUI::UpdateResourcesAmounts()
{
    auto levelInventory = GetWorld()->GetSubsystem<ULevelInventory>();
    if (!levelInventory) {
        return;
    }

    for (const auto& pair : mResourceTextBlocks) {
        if (!pair.Value) {
            continue;
        }

        pair.Value->SetText(FText::AsNumber(levelInventory->GetResource(pair.Key)));
    }
}

void ULevelUI::HideUnitActionsPanel()
{
    if (UnitActionsPanel) {
        UnitActionsPanel->SetVisibility(ESlateVisibility::Hidden);
    }
}
