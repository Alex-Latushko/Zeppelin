// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/TurnManager.h"

#include "Level/LevelGameMode.h"
#include "Messages/MessageBus.h"
#include "Messages/Messages.h"

bool UTurnManager::ShouldCreateSubsystem(UObject* Outer) const
{
    const UWorld* world = Cast<UWorld>(Outer);
    if (!world || !world->IsGameWorld())
    {
        return false;
    }

    const AWorldSettings* worldSettings = world->GetWorldSettings();
    if (!worldSettings)
    {
        return false;
    }

    TSubclassOf<AGameModeBase> gameModeClass = worldSettings->DefaultGameMode;

    return gameModeClass && gameModeClass->IsChildOf(ALevelGameMode::StaticClass());
}

void UTurnManager::StartTurn()
{
    ++mTurnNumber;
    mTurnState = ETurnState::WaitingForPlayer;

    FTurnStarted message;
    UMessageBus::Broadcast(GetWorld(), message);
}

void UTurnManager::Start()
{
    mTurnNumber = 0;
    StartTurn();
}

void UTurnManager::TryToCompleteTurn()
{
    mTurnState = ETurnState::Processing;
    if (CanCompleteTurn()) {
        CompleteTurn();
    }
}

void UTurnManager::CompleteTurn()
{
    mTurnState = ETurnState::Completed;

    // TODO:: wait for other systems (AI) to complete there turn
    StartTurn();
}

void UTurnManager::SetTurnNumber(int32 newTurnNumber)
{
    if (mTurnNumber <= 0) {
        ensureMsgf(false, TEXT("Turn number must be positive!"));
        return;
    }
    mTurnNumber = newTurnNumber;
}

int32 UTurnManager::GetTurnNumber() const
{
    return mTurnNumber;
}

ETurnState UTurnManager::GetTurnState() const
{
    return mTurnState;
}

bool UTurnManager::CanCompleteTurn() const
{
    return true;
}
