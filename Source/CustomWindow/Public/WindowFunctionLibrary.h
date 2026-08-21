// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WindowFunctionLibrary.generated.h"

/**
 * 
 */
class UUserWidget;
UCLASS()
class CUSTOMWINDOW_API UWindowFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = CustomWindow)
	 static bool CreateNewWindow(UGameInstance* Instance,UUserWidget* InWidget,FText PanelName,FVector2D Size, bool IsTopWindow = true, bool bIsIndependent = false);
	UFUNCTION(BlueprintCallable, Category = CustomWindow)
	static bool DestroyWindow(UGameInstance *Instance, FString PanelName);
	UFUNCTION(BlueprintCallable, Category = CustomWindow)
	static void LoadWindow(UGameInstance *Instance, FString PanelName, FVector2D Size);
	UFUNCTION(BlueprintCallable, Category = CustomWindow)
	static void DestroyAllWindow(UGameInstance *Instance);
};
