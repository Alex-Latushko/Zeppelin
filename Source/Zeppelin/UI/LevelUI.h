// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelUI.generated.h"


class UButton;
class UTextBlock;
/**
 *
 */
UCLASS()
class ZEPPELIN_API ULevelUI : public UUserWidget
{
	GENERATED_BODY()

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
};
