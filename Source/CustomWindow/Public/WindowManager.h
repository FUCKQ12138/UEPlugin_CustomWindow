// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "WindowManager.generated.h"

class UUserWidget;
class SWindow;
class SOverlay;
class SHorizontalBox;
UCLASS()
class CUSTOMWINDOW_API UWindowManager : public UObject
{
	GENERATED_BODY()
public:
	bool AddNewWindow(UUserWidget* const InUserWideget, const FString PanelName, FVector2D PanelSize, bool IsTopWindow = true, bool bIsIndependent = false);
	void LoadWindow(const FString PanelName,FVector2D WindowSize = FVector2D(1280,720));
	void DestroyWindow(const TSharedRef<SWindow> TRefWindow);
	bool DestroyWindow(const FString PanelName);
	void DestroyAllWindow();

private:
	void RebuildContent();

	TSharedPtr<SWindow> MainWindow;
	TSharedPtr<SOverlay> ContentOverlay;
	TArray<TSharedPtr<SWindow>> AllWindows;
	bool bIsDestroying = false;
	bool bIsCreatingWindow = false;
	UPROPERTY()
	TArray<UUserWidget*> UMG_Instances;
	TMap<FString, UUserWidget*> UMG_INS_MAP;
	TArray<FString> TabTitles;
	TArray<FVector2D> TabSizes;
	int32 ActiveIndex = 0;

	// Independent windows are not managed by the tab container
	UPROPERTY()
	TMap<FString, UUserWidget*> IndependentWidgets;
	TMap<FString, TSharedPtr<SWindow>> IndependentWindows;
};
