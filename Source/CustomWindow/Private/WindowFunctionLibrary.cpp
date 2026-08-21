// Fill out your copyright notice in the Description page of Project Settings.


#include "WindowFunctionLibrary.h"
#include "WindowInstance.h"
#include "Blueprint/UserWidget.h"
#include "WindowManager.h"
#include "WindowInstance.h"
bool UWindowFunctionLibrary::CreateNewWindow(UGameInstance* Instance,UUserWidget* InWidget,FText PanelName = INVTEXT("FXXK Panel"),FVector2D Size = FVector2D(1280,720), bool IsTopWindow, bool bIsIndependent)
{

	if (Cast<UWindowInstance>(Instance))
	{
		return Cast<UWindowInstance>(Instance)->GetWindowManager().AddNewWindow(InWidget, PanelName.ToString(), Size, IsTopWindow, bIsIndependent);
	}
	//FText TempTextOrigin = FText::FromString("当前gameinstane 类型无法创建自定义窗口，进入项目设置->地图与模式->游戏实例：：更改为 window instance");
	GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("当前gameinstance类型错误，无法使用custom window 函数接口，进入项目设置->地图与模式->游戏实例：：更改为 window instance"));
	return false;
}
bool UWindowFunctionLibrary::DestroyWindow(UGameInstance *Instance, FString PanelName)
{
	if (Cast<UWindowInstance>(Instance))
	{
		return Cast<UWindowInstance>(Instance)->GetWindowManager().DestroyWindow(PanelName);
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("当前gameinstance类型错误，无法使用custom window 函数接口，进入项目设置->地图与模式->游戏实例：：更改为 window instance"));
	return false;
}

void UWindowFunctionLibrary::LoadWindow(UGameInstance *Instance, FString PanelName, FVector2D Size = FVector2d(1280, 720))
{
	if (Cast<UWindowInstance>(Instance))
	{
		Cast<UWindowInstance>(Instance)->GetWindowManager().LoadWindow(PanelName, Size);
		return;
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("当前gameinstance类型错误，无法使用custom window 函数接口，进入项目设置->地图与模式->游戏实例：：更改为 window instance"));
}
void UWindowFunctionLibrary::DestroyAllWindow(UGameInstance *Instance)
{
	if (Cast<UWindowInstance>(Instance))
	{
		Cast<UWindowInstance>(Instance)->GetWindowManager().DestroyAllWindow();
		return;
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 60.f, FColor::Red, TEXT("当前gameinstance类型错误，无法使用custom window 函数接口，进入项目设置->地图与模式->游戏实例：：更改为 window instance"));
}
