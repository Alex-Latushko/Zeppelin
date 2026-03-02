// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ButtonForUnitAction.generated.h"

class UUnitAction;
class UButton;
class UImage;

class UTexture2D;

/**
 *
 */
UCLASS()
class ZEPPELIN_API UButtonForUnitAction : public UUserWidget
{
	GENERATED_BODY()

public:
	void Init(UUnitAction* action);
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	void SetIcon(UTexture2D* texture);

	UFUNCTION()
	void HandleClick();

protected:
	UPROPERTY(meta = (BindWidget))
	UImage* ButtonIcon;

	UPROPERTY(meta = (BindWidget))
	UButton* ActionButton;

	UUnitAction* mAction;
};
