// Fill out your copyright notice in the Description page of Project Settings.


#include "WindowInstance.h"
#include "Engine/GameInstance.h"
#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include<Runtime/SlateCore/Public/Widgets/SWindow.h>
#include "WindowManager.h"


void UWindowInstance::Shutdown()
{
	if (WindowManagerInstance)
	{
		WindowManagerInstance->DestroyAllWindow();
		WindowManagerInstance->RemoveFromRoot();
		WindowManagerInstance = nullptr;
	}
	Super::Shutdown();
}

void UWindowInstance::OnStart()
{
	WindowManagerInstance = NewObject<UWindowManager>();
	WindowManagerInstance->AddToRoot();
}

void UWindowInstance::DestroyAllWindow()
{
	/*for (TSharedPtr<SWindow> Window : MonitorWindows)
	{
		Window->RequestDestroyWindow();
		Window.Reset();
	}*/
	//UWindowManager::GetIns().DestroyAllWindow();
	if (WindowManagerInstance)
		WindowManagerInstance->DestroyAllWindow();
}
