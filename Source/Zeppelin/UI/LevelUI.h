// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelUI.generated.h"


class UButton;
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

protected:
	UPROPERTY(meta = (BindWidget))
	UButton* SaveMapButton;

	UPROPERTY(meta = (BindWidget))
	UButton* LoadMapButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ShowTileIndexesButton;
};
