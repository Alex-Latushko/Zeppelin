// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"

#include "Level/ResourceType.h"

#include "LevelUI.generated.h"

class UButton;
class UTextBlock;
class UUnitActionsPanel;

class ABaseUnit;

/**
 *
 */
UCLASS()
class ZEPPELIN_API ULevelUI : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitUnitActionsPanelWithUnit(const ABaseUnit* unit);

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void HandleSaveMapButtonClicked();

	UFUNCTION()
	void HandleLoadMapButtonClicked();

	UFUNCTION()
	void HandleShowTileIndexesButtonClicked();

	UFUNCTION()
	void HandleCompleteTurnButtonClicked();

	void UpdateTurnNumber();
	void UpdateResourcesAmounts();
	void HideUnitActionsPanel();

protected:
	UPROPERTY(meta = (BindWidget))
	UButton* SaveMapButton;

	UPROPERTY(meta = (BindWidget))
	UButton* LoadMapButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ShowTileIndexesButton;

	UPROPERTY(meta = (BindWidget))
	UButton* CompleteTurnButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TurnNumberTextBlock;

	UPROPERTY(meta = (BindWidget))
	UUnitActionsPanel* UnitActionsPanel;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* FoodAmountTextBlock;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* WoodAmountTextBlock;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MetalAmountTextBlock;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SpiceAmountTextBlock;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* GoldAmountTextBlock;

	TMap<EResourceType, UTextBlock*> mResourceTextBlocks;
};
