// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUtils.h"

namespace CommonUtils {
	void ShowGreenMessageOnScreen(const FString& message)
	{
        if (GEngine) {
            GEngine->AddOnScreenDebugMessage(
                -1,
                3.0f,
                FColor::Green,
                message
            );
        }
	}
}
