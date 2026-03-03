// Fill out your copyright notice in the Description page of Project Settings.


#include "Level/LevelInventory.h"

#include "Level/LevelGameMode.h"

#include "Messages/Messages.h"
#include "Messages/MessageBus.h"

ULevelInventory::ULevelInventory()
{
    mResources.Add(EResourceType::Food, 0);
    mResources.Add(EResourceType::Wood, 0);
    mResources.Add(EResourceType::Metal, 0);
    mResources.Add(EResourceType::Spice, 0);
    mResources.Add(EResourceType::Gold, 0);
}

bool ULevelInventory::ShouldCreateSubsystem(UObject* Outer) const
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

void ULevelInventory::AddResource(EResourceType resourceType, int32 amount)
{
    if (amount <= 0) {
        ensureMsgf(false, TEXT("Resource amount must be positive!"));
        return;
    }

    mResources[resourceType] += amount;

    FResourceAmountChanged msg;
    UMessageBus::Broadcast(GetWorld(), msg);
}

void ULevelInventory::SpendResource(EResourceType resourceType, int32 amount)
{
    if (amount <= 0) {
        ensureMsgf(false, TEXT("Resource amount must be positive!"));
        return;
    }

    mResources[resourceType] -= amount;

    if (mResources[resourceType] <= 0) {
        ensureMsgf(false, TEXT("Non-positive resource amount in the inventory!"));
        mResources[resourceType] = 0;
    }

    FResourceAmountChanged msg;
    UMessageBus::Broadcast(GetWorld(), msg);
}

int32 ULevelInventory::GetResource(EResourceType resourceType) const
{
    return mResources[resourceType];
}

bool ULevelInventory::HasEnoughOf(EResourceType resourceType, int32 amount) const
{
    return mResources[resourceType] > amount;
}
