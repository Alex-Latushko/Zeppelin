// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MessageBus.generated.h"

/**
 * 
 */
UCLASS()
class ZEPPELIN_API UMessageBus : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	template<typename TMessage>
	void static Broadcast(UWorld* world, const TMessage& message) {
		if (!world) {
			return;
		}

		UMessageBus* messageBus = world->GetGameInstance()->GetSubsystem<UMessageBus>();
		if (!messageBus) {
			return;
		}

		messageBus->BroadcastMessage(message);
	}

	template<typename TMessage, typename UObjectType>
	FDelegateHandle static Subscribe(UObjectType* object, void (UObjectType::* func)(const TMessage&)) {
		if (!object) {
			return FDelegateHandle();
		}

		UMessageBus* messageBus = object->GetGameInstance()->GetSubsystem<UMessageBus>();
		if (!messageBus) {
			return FDelegateHandle();
		}

		return messageBus->SubscribeForMessage(object, func);
	}

	template<typename TMessage, typename UObjectType, typename LambdaType>
	FDelegateHandle static SubscribeWeakLambda(
		UObjectType* object,
		LambdaType&& lambda)
	{
		if (!object) {
			return FDelegateHandle();
		}

		UMessageBus* messageBus = object->GetGameInstance()->GetSubsystem<UMessageBus>();
		if (!messageBus) {
			return FDelegateHandle();
		}

		return messageBus->SubscribeForMessageWeakLambda<TMessage>(object, lambda);
	}


	template<typename TMessage>
	using FMessageDelegate = TMulticastDelegate<void(const TMessage&)>;

	template<typename TMessage>
	void BroadcastMessage(const TMessage& message) {
		GetDelegate<TMessage>().Broadcast(message);
	}

	template<typename TMessage, typename UObjectType>
	FDelegateHandle SubscribeForMessage(UObjectType* object, void (UObjectType::*func)(const TMessage&)) {
		return GetDelegate<TMessage>().AddUObject(object, func);
	}

	template<typename TMessage, typename UObjectType, typename LambdaType>
	FDelegateHandle SubscribeForMessageWeakLambda(
		UObjectType* Object,
		LambdaType&& Lambda)
	{
		return GetDelegate<TMessage>().AddWeakLambda(
			Object,
			Forward<LambdaType>(Lambda)
		);
	}

private:
	template<typename TMessage>
	FMessageDelegate<TMessage>& GetDelegate() {
		FName messageName = TMessage::StaticStruct()->GetFName();

		if (!mDelegates.Contains(messageName)) {
			mDelegates.Add(messageName, MakeShared<FMessageDelegate<TMessage>>());
		}

		return *StaticCastSharedPtr<FMessageDelegate<TMessage>>(mDelegates[messageName]);
	}

private:
	TMap<FName, TSharedPtr<void>> mDelegates;
};
