// Copyright Epic Games, Inc. All Rights Reserved.

#include "CustomWindow.h"
#include "WindowManager.h"
#include "WindowFunctionLibrary.h"
#include "Engine/Engine.h"
#include "HAL/IConsoleManager.h"

#define LOCTEXT_NAMESPACE "FCustomWindowModule"

static UWindowManager* GlobalWindowManager = nullptr;

static void TestTabWindowConsole(UWorld* World)
{
	if (World)
	{
		UWindowFunctionLibrary::TestTabWindow(World);
	}
}

static FAutoConsoleCommandWithWorld TestTabWindowCmd(
	TEXT("TestTabWindow"),
	TEXT("Create two test tabs in the default window"),
	FConsoleCommandWithWorldDelegate::CreateStatic(TestTabWindowConsole)
);

void FCustomWindowModule::StartupModule()
{
	GlobalWindowManager = NewObject<UWindowManager>();
	GlobalWindowManager->AddToRoot();
}

void FCustomWindowModule::ShutdownModule()
{
	if (GlobalWindowManager)
	{
		GlobalWindowManager->DestroyAllWindows();
		GlobalWindowManager->RemoveFromRoot();
		GlobalWindowManager = nullptr;
	}
}

UWindowManager* FCustomWindowModule::GetWindowManager()
{
	return GlobalWindowManager;
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FCustomWindowModule, CustomWindow)