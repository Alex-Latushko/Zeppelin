// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TurnManager.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class ETurnState : uint8
{
	WaitingForPlayer,
	Processing,
	Completed
};

UCLASS()
class ZEPPELIN_API UTurnManager : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

	void Start();
	void TryToCompleteTurn();

	void SetTurnNumber(int32 newTurnNumber);
	int32 GetTurnNumber() const;

	ETurnState GetTurnState() const;

private:
	void StartTurn();
	void CompleteTurn();
	bool CanCompleteTurn() const;

private:
	int32 mTurnNumber = 0;
	ETurnState mTurnState;
};
