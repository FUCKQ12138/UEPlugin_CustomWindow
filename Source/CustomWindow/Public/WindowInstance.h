// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "UObject/Object.h"
#include "WindowInstance.generated.h"

/**
 * 
 */
class UWindowManager;
class UUserWidget;
UCLASS() 
class CUSTOMWINDOW_API UWindowInstance : public UGameInstance
{
	GENERATED_BODY()
public:
	virtual void Shutdown() override;
	virtual void OnStart() override;
	void DestroyAllWindow();
	UWindowManager &GetWindowManager()
	{
		return *WindowManagerInstance;
	};
protected:
	
	UWindowManager *WindowManagerInstance;
};

